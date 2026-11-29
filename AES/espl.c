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
 * \file espl.c
 * \ingroup ESPL
 * \brief Emergency Steering support PLanning
 *
 * Architect: Dominik Lenk
 * Owner: Rolf Bensemann
 *
 */

 /******************************************************************************/
 /*                Inclusion of necessary DSTD headers                         */
 /******************************************************************************/
#include "dstring.h"
#include "dstdbool.h"
#include "dfloat.h"

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "espl.h"
#include "espl_dbg.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "casp_gen.h"
#include "casp_obj.h"
#include "casp_pln.h"
#include "gl2d.h"
#include "gl2dfloat.h"
#include "mtlisiconv.h"

/**
 * \addtogroup ESPL
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/**
 * \brief Resolution of the polynomial
 *
 * \verification
 * \vrevw
 */
#define POLY_X_RES_CM (10)

/**
 * \brief convert factor from decimal meter to meter
 *
 * \verification
 * \vrevw
 */
#define CONV_DM_TO_CM (10)

/**
 * \brief minimum time to collision for update the goal position to the collision target
 *
 * \verification
 * \vrevw
 */
#define MIN_TTC_FOR_COL_TA_UP (0.8F)

/**
 * \brief Maximum distance to the lane marking in the previous cycle for a jump to be considered a lane change
 * \verification
 * \vrevw
 */
#define MAX_DIST_BEFORE_JUMP_M (0.3F)

/**
 * \brief Maximum jump for a lane marking when the classification changes during a lane crossing
 * \verification
 * \vrevw
 */
#define MAX_JUMP_LANE_CHG_M (0.4F)

/**
 * \brief define boundary array index for left and right side
 * \verification
 * \vrevw
 */
#define LEFT_BD_IDX_ARRAY  {CASP_BOUNDARY_IDX_R, CASP_BOUNDARY_IDX_L, CASP_BOUNDARY_IDX_LL, CASP_BOUNDARY_IDX_RBL}
#define RIGHT_BD_IDX_ARRAY {CASP_BOUNDARY_IDX_L, CASP_BOUNDARY_IDX_R, CASP_BOUNDARY_IDX_RR, CASP_BOUNDARY_IDX_RBR}

/**
 * \brief Time define the path extension distance with considering of the current vehicle velocity
 * \verification
 * \vrevw
 */
#define PATH_EXTENTION_TIME (3.5F)

/**
 * \brief Time define the time the end of the extension path is reached with considering of controller gains lookahead margins
 * \verification
 * \vrevw
 */
#define CTRL_LAH_MARGIN_TIME (1.0F)

/**
 * \brief Define the minimum margin for the evasion path from the road edge
 * \verification
 * \vrevw
 */
#define ROAD_EDGE_SAFETY_MARGIN_CM (50)

/**
 * \brief Define the minimum y margin for the evasion path from the provided freespace space
 * \verification
 * \vrevw
 */
#define LAT_DISP_SAFETY_MARGIN_CM (50)

/**
 * \brief Define an extra margin for tolerance to adjacent lane border for path update abort check
 * \verification
 * \vrevw
 */
#define UPDATE_EXTRA_Y_TOL_MARGIN (30)

/**
 * \brief Define an extra margin for maximal lateral acceleration of updated path
 * \verification
 * \vrevw
 */
#define UPDATE_EXTRA_ACC_TOL_MARGIN (0.2F)

/**
 * \brief Define a minimum distance which is required to activate the maneuver
 * \vrevw
 */
#define MIN_START_COLL_DIST_CM (300)

/**
 * \brief Define a maximal tolerated jump of align lane during update phase where no abort is required
 * \vrevw
 */
#define ALIGN_LANE_JUMP_TOL (1.8F)

/**
 * \brief Define iteration loops to finding the x length of optimized path
 * \vrevw
 */
#define OPT_PATH_ITER_LOOPS (8U)

/**
 * \brief Define the minimum x margin after collision point for planning
 * \vrevw
 */
#define OPT_PATH_MIN_X_MARGIN (4.0F)

/**
 * \brief Define a factor which define the minimum y margin at the x end search margin relative to the y margin at collision point
 * \vrevw
 */
#define OPT_PATH_Y_END_MARGIN_FAC (0.66F)

/**
 * \brief Define the minimum y offset for optimized path planning
 * \vrevw
 */
#define OPT_PATH_MIN_Y_OFS (0.0001F)

/**
 * \brief Define for path optimization the increase factor minimum limit increasing
 * \vrevw
 */
#define MIN_OFS_INC_FAC_DEFAULT (0.25F)
#define MIN_OFS_INC_FAC_MAX_VAL  (0.9F)
#define MIN_OFS_INC_FAC_MARGIN_THRES1  (0.5F)
#define MIN_OFS_INC_FAC_MARGIN_THRES2  (0.3F)

/**
 * \brief Define the maximum number of optimization path calculations
 * \vrevw
 */
#define MAX_OPT_LOOPS (5U)

/**
 * \brief Define the minimum time which return control must be active before checking the finish conditions
 * \vrevw
 */
#define MIN_TIME_RET_CTRL_ACT_MS (2000U)


/**
 * \brief Define the minimum time after the collision point the vehicle has freespace with the assumption of driving with the current velocity
 * \vrevw
 */
#define MIN_TIME_IN_FREE_SPACE (5.0F)


/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
 * \brief Enum of polynomial data identifier
 *
 * \verification
 * \vrevw
 */
enum espl_lc_poly_out_data_id_E
{
    LC_POLY_OUT_YPOS = 0,
    LC_POLY_OUT_ANG = 1,
    LC_POLY_OUT_CURV = 2
};

struct espl_poly_pt_def_S
{
    struct GL2D_frame_f32_S start_pt;
    struct GL2D_frame_f32_S end_pt;
    struct GL2D_frame_f32_S extend_pt;
};

struct espl_coll_target_data_S
{
    f32 dist_to_coll_evasion_pt;
    f32 lat_disp_limit_corr_y_shift;
    u32 id;
    u32 last_valid_timestamp_us;
    si16 lane_safety_margin_cm;
    bool_T is_avoid_dir_right;
    bool_T is_limit_road_edge;
    bool_T road_edge_act;
    bool_T is_head_on_trgt;
};


struct espl_lane_cross_data_S
{
    /* Lateral offset of the left lane marking in the previous cycle */
    f32 prev_left_y_m;
    /* Lateral offset of the right lane marking in the previous cycle */
    f32 prev_right_y_m;
    /* Validity flag of the left lane marking in the previous cycle */
    bool_T prev_left_valid;
    /* Validity flag of the right lane marking in the previous cycle */
    bool_T prev_right_valid;
    /* flag indicating if reference lane was shifted */
    bool_T is_ref_lane_shifted;
};

struct espl_emer_steer_mode_spec_cfg_S
{
   u16 cap_angle_tol_10th_mrad;
   u8 head_on_trgt_spd_fac_100th;
   u8 max_lat_acc_dmps2;
   u8 target_lat_acc_dmps2;
   u8 lat_offset_plan_traj_tol_cm;
};

/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.

 * \verification
 * \vrevw
 */
struct espl_data_S
{
    /**
     * module configuration
     */
    struct ESPL_cfg_S config;
    /**
     * variant configuration
     */
    const struct CASP_variant_cfg_S* p_variant_config;
    /**
     * debug data
     */
#ifdef XESPL_DBG_ENABLE
    struct ESPL_dbg_data_S dbg_data;
#endif
    /**
     * emergency steering path in polynom interpretation in ego coord.
     */
    struct CASP_planned_path_S ess_path;
    /**
     * emergency steering path with start and end point definition in ego coord.
     */
    struct espl_poly_pt_def_S path_pt_def;
    /**
     * collision target data
     */
    struct espl_coll_target_data_S coll_data;
    /**
     * lane cross data
     */
    struct espl_lane_cross_data_S lane_cross_data;
    /**
     * emergency steering mode specific configuration
     */
    struct espl_emer_steer_mode_spec_cfg_S mode_spec_cfg;
    /**
     * reference control position
     */
    f32 ref_ctrl_pos;
    /**
     * distance to the road lane where the extension path shall be aligned after evasion
     */
    f32 y_dist_to_align_lane;
    /**
     * distance of the collision point to the align lane
     */
    f32 y_coll_pt_to_align_lane;
    /**
     * flag indicates if path extension is triggered
     */
    bool_T is_path_extension_triggered;
    /**
     * Timestamp of the previous execution (ego motion compensation)
     */
    u32 prev_timestamp_us;
    /**
     * Update counter of ESPL
     */
    u8 update_count;
    /**
     * internal update state of evasion maneuver (1- update to collison target remeasurment, 2- only ego motion update, 3- add path extension parallel to ref. lane)
     */
    u8 update_state;
    /**
     * status of module
     */
    enum CASP_status_code_E status;
    /**
     * error code of module
     */
    enum CASP_error_code_E error;
    /**
     * flag indicating if module configuration is set or not
     */
    bool_T config_is_set;
    /**
     * flag indicating if variant configuration is set or not
     */
    bool_T var_config_is_set;
    /**
     * flag indicating if the request to avoid an obstacle is new or not
     */
    bool_T emergency_steering_active;
    /**
     * flag indicating if the maneuver successfull executed
     */
    bool_T maneuver_executed;
    /**
     * flag indicating if heading alignment is complete
     */
    bool_T heading_alignment_complete;
    /**
     * Start up completed flag
     */
    bool_T is_startup_complete;
    /**
     * return path mode active flag
     */
    bool_T is_return_ctrl;
    /**
     * blocking ID why evasion trajectory was not possible to plan
     */
    u8 act_blocking_id;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct espl_data_S g_espl;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static void GetDefaultEsplConfig(struct ESPL_cfg_S* p_config);

static bool_T SetEmerSpecConfig(const struct ESPL_cfg_S* p_cfg, enum CASP_emer_steer_mode_E mode, struct espl_emer_steer_mode_spec_cfg_S* p_spec_cfg);

static void SetEsplOutputInvalid(const struct ESPL_output_S *p_output);

static bool_T IsBoundaryValid(const struct CASP_boundary_S *p_boundary);

static bool_T IsBoundaryUseable(const struct CASP_boundary_S* const p_boundary,f32 coll_dist_m);

static void UpdateBlockingId(bool_T is_error, u8 set_id);

static enum CASP_espl_blocking_reason_E MapBlockingIdToCaspReason(u8 blocking_id);

static void EgoMotionEstimation(const struct CASP_host_state_base_S* p_host_state, struct GL2D_frame_f32_S *p_ego_motion_est);

static void InvertTrafoFrameF32(struct GL2D_frame_f32_S* p_frm, const struct GL2D_frame_f32_S* p_trafo);

static void CalcLaneCrossingData(const struct CASP_boundary_S* const left_boundary,
                                 const struct CASP_boundary_S* const right_boundary,
                                 bool_T is_avoid_dir_right);

static void CalcOptPath(struct GL2D_frame_f32_S* p_end_pt,
                        const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                        const struct GL2D_point_f32_S* p_intermediate_pt,
                        f32 x_shift, f32 y_abs_plan_ofs, f32 search_range_extend_fac);

static f32 SearchPolyXPosByGivenY(const struct MTLI_cubic_polynomial_f32_S* const p_poly, f32 y_n, f32 x_s, f32 x_e);

static void PlanInitialPath(const struct ESPL_input_S *p_input);

static void UpdatePath(const struct ESPL_input_S *p_input);

static void UpdateReturnCtrl(const struct ESPL_input_S *p_input);

static void UpdateHeadingAlign(const struct ESPL_input_S* p_input);

static void SetGenericOutputs(const struct ESPL_input_S *p_input,
                              const struct ESPL_output_S *p_output);

static void CalculateEsplOutput(const struct ESPL_input_S *p_input,
                                const struct ESPL_output_S *p_output);


static void ProcessEspl(const struct ESPL_input_S *p_input,
                        const struct ESPL_output_S *p_output);

static void GetGoalPtsFromTube(struct GL2D_point_f32_S *p_goal_pt,
                               const struct CASP_collision_target_S* const p_target_to_avoid,
                               f32 ang_to_ref_lane,
                               bool_T is_head_on_trgt,
                               bool_T is_evasion_dir_right);

static f32 DetLaneBasedYMargin(const struct GL2D_point_f32_S* const p_goal_pt,
                               const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                               si16 safety_margin_cm, bool_T is_right_side);

static void  DeterminePoly3rdOrder(struct CASP_lat_plan_quintic_poly_S* p_poly_out,
                                   const struct GL2D_frame_f32_S* p_pt0,
                                   const struct GL2D_frame_f32_S* p_pt1);

static f32 DetermineDataFromPoly(const struct CASP_lat_plan_quintic_poly_S* p_poly,u8 poly_order,
                                 f32 xi, enum espl_lc_poly_out_data_id_E poly_out_id);

static f32 DetermineLatAcc(const struct CASP_lat_plan_quintic_poly_S* const p_poly_path,f32 vel_mps);


static bool_T UpdateAdvOptMargins(f32* p_x_opt_margin,f32* p_y_opt_margin, const struct GL2D_point_f32_S* p_evasion_pt,
                                  const struct CASP_boundary_S* p_limit_lane, bool_T right_steering_possible);

static bool_T DetermineAdvOptPath(const struct GL2D_point_f32_S* p_evasion_pt,
                                  const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                                  f32 vel, f32 x_margin, f32 y_margin, f32 search_range_fac);

static f32 NewOptPathUpdate(const struct GL2D_frame_f32_S* p_end_pt,f32* p_opt_saved_path_lat_acc, bool_T* p_saved_path_valid, f32 limit_lat_acc, f32 vel, f32 x_max);

static void IncYPlanOfs(f32* p_y_plan_ofs, f32 abs_lat_acc, f32 target_lat_acc, f32 limit_lat_acc, f32 y_margin);

static void DecYPlanOfs(f32* p_y_plan_ofs, f32 path_len, f32 evasion_pt_x, f32 x_margin);

static void PolyLineEgoMotionCompensation(struct espl_poly_pt_def_S* p_poly_pt_def,
                                          const struct GL2D_frame_f32_S* p_trafo,
                                          const struct CASP_lat_plan_quintic_poly_S* p_poly,
                                          u8 update_state);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * \brief Returns the default configuraion.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultEsplConfig(struct ESPL_cfg_S* p_config)
{
    struct ESPL_cfg_S cfg = ESPL_CFG_S_DEF;
    *p_config = cfg;
}

/**
 * \brief Sets the emergency steering mode specific configuration based on the operation mode.
 *
 * \param[in] p_cfg: pointer to configuration
 * \param[in] mode: The current operation mode.
 * \param[out] p_spec_cfg: specifig configuration
 * \return bool_T: TRUE if configuration is set successfully, FALSE otherwise.
 */
static bool_T SetEmerSpecConfig(const struct ESPL_cfg_S* p_cfg, enum CASP_emer_steer_mode_E mode, struct espl_emer_steer_mode_spec_cfg_S* p_spec_cfg)
{
    bool_T ret_val = TRUE;

    switch(mode)
    {
        case CASP_ESM_AES_IN_LANE:
            p_spec_cfg->cap_angle_tol_10th_mrad = p_cfg->aes_cap_angle_tol_10th_mrad;
            p_spec_cfg->max_lat_acc_dmps2 = p_cfg->aes_max_lat_acc_dmps2;
            p_spec_cfg->target_lat_acc_dmps2 = p_cfg->aes_target_lat_acc_dmps2;
            p_spec_cfg->lat_offset_plan_traj_tol_cm = p_cfg->aes_lat_offset_plan_traj_tol_cm;
            p_spec_cfg->head_on_trgt_spd_fac_100th = p_cfg->aes_head_on_trgt_spd_fac_100th;
            break;

        case CASP_ESM_ESS:
        case CASP_ESM_ESS_NO_ROAD_EDGE:
            p_spec_cfg->cap_angle_tol_10th_mrad = p_cfg->ess_cap_angle_tol_10th_mrad;
            p_spec_cfg->max_lat_acc_dmps2 = p_cfg->ess_max_lat_acc_dmps2;
            p_spec_cfg->target_lat_acc_dmps2 = p_cfg->ess_target_lat_acc_dmps2;
            p_spec_cfg->lat_offset_plan_traj_tol_cm = p_cfg->ess_lat_offset_plan_traj_tol_cm;
            p_spec_cfg->head_on_trgt_spd_fac_100th = p_cfg->ess_head_on_trgt_spd_fac_100th;
            break;

        default:
            /* In case of an unknown operation mode, do not set a specific config and return an error */
            ret_val = FALSE;
            break;
    }

    return ret_val;
}

/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 */
static void SetEsplOutputInvalid(const struct ESPL_output_S *p_output)
{
    if (NULL != p_output->emergency_steering_profile)
    {
        p_output->emergency_steering_profile->valid = FALSE;
    }
    if (NULL != p_output->ess_planning_state)
    {
        p_output->ess_planning_state->valid = FALSE;
        p_output->ess_planning_state->blocking_reason = CASP_EBR_NONE;
    }
}

/**
 * \brief Check if boundary is valid
 *
 * \param[in] p_boundary relevant boundary lane
 * \return flag indicate if boundary is valid
 */
static bool_T IsBoundaryValid(const struct CASP_boundary_S *p_boundary)
{
    bool_T ret_val;

    if (CASP_BT_NONE == p_boundary->type)
    {
        ret_val = FALSE;
    }
    else
    {
        ret_val = TRUE;
    }

    return ret_val;
}

/**
 * \brief Check if boundary is usable for ESS planning
 *
 * \param[in] p_boundary relevant boundary lane
 * \param[in] coll_dist_m distance to collision target
 * \return flag indicate if boundary usable
 */
static bool_T IsBoundaryUseable(const struct CASP_boundary_S* const p_boundary,f32 coll_dist_m)
{
    bool_T is_boundary_useable = FALSE;

    if ((CASP_LQ_DETECTED == p_boundary->quality) && ((f32)p_boundary->unextended_detect_end_m >= coll_dist_m))
    {
        is_boundary_useable = TRUE;
    }

    return (is_boundary_useable);
}

/**
 * \brief This function updates blocking ID dependent of planning problem
 *
 * \param[in]  is_error flag indicate planning problem
 * \param[in] set_id ID which shall set in case of planning problem
 */
static void UpdateBlockingId(bool_T is_error, u8 set_id)
{
    g_espl.act_blocking_id = ((0U == g_espl.act_blocking_id) && !is_error) ? set_id : g_espl.act_blocking_id;
#ifdef XESPL_DBG_ENABLE
    g_espl.dbg_data.act_blocking_id = g_espl.act_blocking_id;
#endif
}

/**
 * \brief Maps internal ESPL blocking ID to CASP blocking reason enum.
 *
 * \param[in] blocking_id: Internal ESPL blocking identifier
 * \return Corresponding CASP_espl_blocking_reason_E enum value
 */
static enum CASP_espl_blocking_reason_E MapBlockingIdToCaspReason(u8 blocking_id)
{
    enum CASP_espl_blocking_reason_E reason;

    switch (blocking_id)
    {
    case 0U:
        reason = CASP_EBR_NONE;
        break;
    case 1U:
        reason = CASP_EBR_EVASION_DIR_UNKNOWN;
        break;
    case 2U:
        reason = CASP_EBR_LIMIT_LANE_NOT_USABLE;
        break;
    case 3U:
        reason = CASP_EBR_INSUFFICIENT_LAT_MARGIN;
        break;
    case 4U:
        reason = CASP_EBR_TRAJ_LAT_ACC_LIMIT_EXCEEDED;
        break;
    case 5U:
        reason = CASP_EBR_ONCOMING_ADJACENT_LANE;
        break;
    case 6U:
        reason = CASP_EBR_ADJ_LANE_POTENTIAL_COLLISION;
        break;
    case 7U:
        reason = CASP_EBR_ALIGN_LANE_DERIV_EVAL_FAILED;
        break;
    case 8U:
        reason = CASP_EBR_TEST_ALIGN_LANE_END_EVAL_FAILED;
        break;
    case 10U:
        reason = CASP_EBR_COLL_TARGET_TOO_CLOSE;
        break;
    case 11U:
        reason = CASP_EBR_OPT_HORIZON_MARGIN_EXCEEDED;
        break;
    case 12U:
        reason = CASP_EBR_ALIGN_LANE_COLL_EVAL_FAILED;
        break;
    case 13U:
        reason = CASP_EBR_ROAD_EDGE_NOT_USABLE;
        break;
    case 14U:
        reason = CASP_EBR_LAT_DISP_LIMIT_EVAL_FAILED;
        break;
    case 15U:
        reason = CASP_EBR_UNSUPPORTED_OPERATION_MODE;
        break;
    case 16U:
        reason = CASP_EBR_INSUFFICIENT_FREE_SPACE;
        break;
    case 103U:
        reason = CASP_EBR_UPDATE_ALIGN_DERIV_EVAL_FAILED;
        break;
    case 104U:
        reason = CASP_EBR_UPDATE_COLL_TARGET_LOST_TIMEOUT;
        break;
    case 105U:
        reason = CASP_EBR_UPDATE_LIMIT_LANE_MARGIN_VIOLATED;
        break;
    case 106U:
        reason = CASP_EBR_UPDATE_ALIGN_LANE_EVAL_FAILED;
        break;
    case 107U:
        reason = CASP_EBR_UPDATE_EXT_LANE_EVAL_FAILED;
        break;
    case 108U:
        reason = CASP_EBR_UPDATE_TEST_ALIGN_EVAL_FAILED;
        break;
    case 109U:
        reason = CASP_EBR_UPDATE_MANEUVER_COMPLETED;
        break;
    case 110U:
        reason = CASP_EBR_UPDATE_LAT_ACC_EXCEEDED;
        break;
    case 111U:
        reason = CASP_EBR_UPDATE_ALIGN_LANE_JUMP_DETECTED;
        break;
    case 112U:
        reason = CASP_EBR_RETURN_CTRL_NOT_SUPPORTED;
        break;
    default:
        reason = CASP_EBR_NONE;
        break;
    }

    return reason;
}

/**
 * \brief This function computes the deltas in the ego motion between this cycle and the previous one
 *
 * \param[in]  p_host_state : pointer to the host data used to estimate the ego motion
 * \param[out] p_ego_motion_est  : pointer to store the ego motion estimation data
 *
 *  This function computes the deltas in the ego motion between this cycle and the previous one
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 883}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void EgoMotionEstimation(const struct CASP_host_state_base_S* p_host_state, struct GL2D_frame_f32_S *p_ego_motion_est)
{
    f32 dt_s;
    f32 dist_driven;
    f32 dist_lateral;
    f32 lat_dir_ang;
    f32 long_dir_ang;
    u32 delta_time;

    /* cycle time determination with overflow protection */
    if(p_host_state->timestamp_us > g_espl.prev_timestamp_us)
    {
        delta_time = p_host_state->timestamp_us - g_espl.prev_timestamp_us;
    }
    else
    {
        /* Elapsed time with wrap around */
        delta_time = (U32_MAX - g_espl.prev_timestamp_us) +
                     (p_host_state->timestamp_us + 1U);
    }

    /* Get the current ego position relative to the start coordinate system */
    dt_s = (f32)delta_time * MTLI_USEC_TO_SEC_F32;
    if(!MTLI_IsZeroF32(dt_s))
    {
        p_ego_motion_est->angle_rad = MTLI_ConvDegToRad(p_host_state->yaw_rate_degps) * dt_s;

        dist_driven = dt_s * p_host_state->velocity_long_mps;
        dist_lateral = dt_s * p_host_state->velocity_lat_mps;

        long_dir_ang = p_ego_motion_est->angle_rad*0.5F;
        lat_dir_ang = long_dir_ang + MTLI_HALF_PI_F32;

        p_ego_motion_est->p.x = (dist_driven * MTLI_CosF32Rad(long_dir_ang)) + (dist_lateral * MTLI_CosF32Rad(lat_dir_ang));
        p_ego_motion_est->p.y = (dist_driven * MTLI_SinF32Rad(long_dir_ang)) + (dist_lateral * MTLI_SinF32Rad(lat_dir_ang));

    }
}

/**
* \brief This function computes invert trafo transformation
*
* \param[inout]   p_frm frame modified with trafo
* \param[in]      p_trafo transformation frame
*/
static void InvertTrafoFrameF32(struct GL2D_frame_f32_S* p_frm, const struct GL2D_frame_f32_S* p_trafo)
{
    struct GL2D_trafo_f32_S trafo;

    f32 dx = (p_frm->p.x - p_trafo->p.x);
    f32 dy = (p_frm->p.y - p_trafo->p.y);

    GL2D_SetTrafoF32(&trafo, p_trafo->angle_rad, p_trafo->p.x, p_trafo->p.y);

    p_frm->p.x = (dx * trafo.rot.trig.cos_f32) + (dy * trafo.rot.trig.sin_f32);
    p_frm->p.y = (dy * trafo.rot.trig.cos_f32) - (dx * trafo.rot.trig.sin_f32);
    p_frm->angle_rad -= p_trafo->angle_rad;

}

/**
* \brief This function computes lane crossing data
*
* \param[in] left_boundary left boundary polynomial
* \param[in] right_boundary right boundary polynomial
* \param[in] is_avoid_dir_right flag indicate if avoid direction is right
*/
static void CalcLaneCrossingData(const struct CASP_boundary_S* const left_boundary,
                                 const struct CASP_boundary_S* const right_boundary,
                                 bool_T is_avoid_dir_right)
{
    bool_T close_enough = FALSE;
    bool_T jump_occured = FALSE;
    f32 lane_y_new_m;

    bool_T lane_crossing = FALSE;

    /* Left lane marking crossing */
    if (IsBoundaryValid(right_boundary) && (is_avoid_dir_right == g_espl.lane_cross_data.is_ref_lane_shifted))
    {
        /* Check if we were close enough to the lane marking in the previous cycle */
        if ((g_espl.lane_cross_data.prev_left_y_m < MAX_DIST_BEFORE_JUMP_M) &&
            (TRUE == g_espl.lane_cross_data.prev_left_valid))
        {
            close_enough = TRUE;
        }

        /* Check that the right lane is the same as the one that was previously a left one */
        lane_y_new_m = right_boundary->polynomial.d;
        if (MTLI_AbsF32(g_espl.lane_cross_data.prev_left_y_m - lane_y_new_m) < MAX_JUMP_LANE_CHG_M)
        {
            jump_occured = TRUE;
        }

        /* All condition are fulfilled? */
        if (TRUE == (close_enough && jump_occured))
        {
            lane_crossing = TRUE;
        }
    }
    else
    {
        /* Do nothing */
    }
    /* Store data for the next cycle */
    if (IsBoundaryValid(left_boundary))
    {
        g_espl.lane_cross_data.prev_left_y_m = left_boundary->polynomial.d;
        g_espl.lane_cross_data.prev_left_valid = TRUE;
    }
    else
    {
        g_espl.lane_cross_data.prev_left_valid = FALSE;
    }

    /* Reset the common variables */
    close_enough = FALSE;
    jump_occured = FALSE;

    /* Right lane marking crossing */
    if (IsBoundaryValid(left_boundary) && (is_avoid_dir_right != g_espl.lane_cross_data.is_ref_lane_shifted))
    {
        /* Check if we were close enough to the lane marking in the previous cycle */
        if ((g_espl.lane_cross_data.prev_right_y_m > - MAX_DIST_BEFORE_JUMP_M) &&
            (TRUE == g_espl.lane_cross_data.prev_right_valid))
        {
            close_enough = TRUE;
        }

        /* Check that the left lane is the same as the one that was previously a right one */
        lane_y_new_m = left_boundary->polynomial.d;
        if (MTLI_AbsF32(g_espl.lane_cross_data.prev_right_y_m - lane_y_new_m) < MAX_JUMP_LANE_CHG_M)
        {
            jump_occured = TRUE;
        }

        /* All condition are fulfilled? */
        if (TRUE == (close_enough && jump_occured))
        {
            lane_crossing = TRUE;
        }
    }
    else
    {
        /* Do nothing */
    }
    /* Store data for the next cycle */
    if (TRUE == IsBoundaryValid(right_boundary))
    {
        g_espl.lane_cross_data.prev_right_y_m = right_boundary->polynomial.d;
        g_espl.lane_cross_data.prev_right_valid = TRUE;
    }
    else
    {
        g_espl.lane_cross_data.prev_right_valid = FALSE;
    }

    /* switch reference lane if lane crossing detected */
    if(lane_crossing)
    {
        g_espl.lane_cross_data.is_ref_lane_shifted = FALSE == g_espl.lane_cross_data.is_ref_lane_shifted;
    }
}

/**
 * \brief Calculates end point of evasion 3rd polyonmial path under the constraint to pass given the intermediate point
 *
 * \param[out] p_end_pt: end point of the evasion path
 * \param[in] p_lane: reference lane for orientation, planning is relative to the reference
 * \param[in] p_intermediate_pt: intermediate point where the evasion path should pass
 * \param[in] x_shift: x_shift defines where the evasion 3rd polynomial starts start_pt(x_shift,0,angle=0)
 * \param[in] y_abs_plan_ofs: y-shift/offset relative to intermediate point
 * \param[in] search_range_extend_fac: define the search range of xn scaled with intermediat point x position
 *
 * \details Mathematical backround:
 *             Pt(xi,yi) of intermediate postion poly. should pass, Pt(xn,yn) end point of poly. where yn is given and xm is searched
 *             y = a*x^3+b*x^2+c*x*d, y2, 1st deriviate y' = 3*a*x^2+2*b*x+c
 *             With start point Pt(0,0) and y(0)' = 0 -> d=0, c=0
 *             This leads to yn = a*xn^3+b*xn^2, yn' = 3*a*xn^2+2*b*xn, yi = a*xi^3+b*xi^2 --> 3 equation with 3 not known variables a,b,xn
 *             With elimination of a,b: 0 = xn^3*(-yi) + xn^2*(-yn*xi^2) + xn*(3*yn*xi^2+yn'*xi^3) + yn*xi^3
 *          Iteration search:
 *             For the iterative determination of xn following formula is used iter_err_term = xn^3*(-yi) + xn^2*(-yn*xi^2) + xn*(3*yn*xi^2+yn'*xi^3) + yn*xi^3
 *             iter_err_term shall be reduced close to zero
 *          Search range for xn is given by initial tX value and stepDist value:
 *             ] 1.0 , 1.0+search_range_extend_fac [ * length-intermediate-point(xi)
 *             If the the theoretical xn value is over this limit the final calculation stops at the boarder.
 *
 */
static void CalcOptPath(struct GL2D_frame_f32_S* p_end_pt,
                        const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                        const struct GL2D_point_f32_S* p_intermediate_pt,
                        f32 x_shift, f32 y_abs_plan_ofs, f32 search_range_extend_fac)
{
   f32 dir_mulitply = (p_intermediate_pt->y > 0.0F) ? 1.0F : -1.0F;
   f32 xi = p_intermediate_pt->x - x_shift;
   f32 yi = p_intermediate_pt->y;
   f32 yn0 = p_intermediate_pt->y + (y_abs_plan_ofs * dir_mulitply);
   f32 yn1, term3, term2, term1, term0;
   f32 tX = xi * (1.0F + (0.5F * search_range_extend_fac));
   f32 tX_back_shifted, tX2;
   f32 stepDist = xi * 0.25F * search_range_extend_fac;
   f32 iter_err_term;
   f32 xi2 = xi*xi;
   f32 xi3 = xi2*xi;
   u8 i;

   /* solve 3rd order equation with iterative approximation to determine the length xm of the path */
   for (i = 0U; i < OPT_PATH_ITER_LOOPS; i++)
   {
       /* yn1 derivative of the end point will derived from reference lane */
       tX_back_shifted = tX + x_shift;
       yn1 = ((3.0F * p_lane->a) * (tX_back_shifted * tX_back_shifted)) + (2.0F * (p_lane->b * tX_back_shifted)) + p_lane->c;

       /*equation for length xm of the path */
       term3 = -yi;
       term2 = -yn1 * xi2;
       term1 = (3.0F * (yn0 * xi2)) + (yn1 * xi3);
       term0 = -2.0F * (yn0 * xi3);
       tX2 =tX * tX;
       iter_err_term = ((tX2 * tX) * term3) + (tX2 * term2) + (tX * term1) + term0;

       /* adapt x length for next loop -> step size will be reduced which each loop */
       if ((iter_err_term * dir_mulitply) > 0.0F)
       {
           tX = tX + stepDist;
       } else
       {
           tX = tX - stepDist;
       }
       stepDist = stepDist * 0.5F;
   }

   p_end_pt->p.x = tX+x_shift;
   p_end_pt->p.y = yn0;
   p_end_pt->angle_rad = MTLI_AtanF32Rad(yn1);
}

/**
 * \brief Calculates the x-coordinate (x_n) of a 3rd order polynomial for a given y-coordinate (y_n).
 *
 * \param[in] p_poly: Pointer to the 3rd order polynomial.
 * \param[in] y_n: The given y-coordinate.
 * \param[in]  x_s: search_range start position
 * \param[in]  x_e: search_range end position
 * \return x_n searched x distance
 *
 * \details This function determines the x-coordinate (x_n) where a 3rd order polynomial reaches a specified y-coordinate (y_n).
 *          It uses an iterative search algorithm.
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 SearchPolyXPosByGivenY(const struct MTLI_cubic_polynomial_f32_S* const p_poly, f32 y_n, f32 x_s, f32 x_e)
{
    f32 x_n = (x_s+x_e)*0.5F;  /* Initial guess for xn */
    f32 step_dist = (x_e-x_s)*0.25F; /* Initial step size */
    f32 y_x, dy_x;
    f32 poly_sign;
    u8 i;

    /* check increasing/decreasing sign only once, assumption is that no direction change in the search window defined by x_s - x_e */
    (void)MTLI_EvalDerivPoly3rdDegF32(&dy_x, p_poly, x_n);
    poly_sign = MTLI_SignF32(dy_x);

    for (i = 0U; i < OPT_PATH_ITER_LOOPS; i++)
    {
        (void)MTLI_EvalPoly3rdDegF32(&y_x, p_poly, x_n);

        /* Adapt xn for next loop */
        if (((y_n-y_x)*poly_sign) > 0.0F)
        {
            x_n = x_n + step_dist;
        }
        else
        {
            x_n = x_n - step_dist;
        }
        step_dist *= 0.5F; /* Reduce step size */
    }

    return x_n;
}

/**
 * \brief calculates path from given points and updates it if constraints fullfilled and lateral acceleration is lower then the current saved path
 *
 * \param[inout] p_end_pt: Pointer to the end point of the path. This will be updated if a better path is found.
 * \param[inout] p_opt_saved_path_lat_acc: Pointer to the lateral acceleration of the currently saved optimized path.  Updated if a better path is found.
 * \param[out] p_saved_path_valid: Pointer to a boolean indicating if a valid optimized path has been saved. Updated if a better path is found.
 * \param[in] limit_lat_acc: The limiting lateral acceleration.
 * \param[in] vel: Ego vehicle velocity in m/s.
 * \param[in] x_max: Maximum x-coordinate for the end point.
 * \return The absolute lateral acceleration of the calculated path.
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 NewOptPathUpdate(const struct GL2D_frame_f32_S* p_end_pt,f32* p_opt_saved_path_lat_acc, bool_T* p_saved_path_valid, f32 limit_lat_acc, f32 vel, f32 x_max)
{
    struct CASP_lat_plan_quintic_poly_S loop_quintic_poly;
    f32 abs_lat_acc;

    /* determine path + max. lateral acceleration */
    DeterminePoly3rdOrder(&loop_quintic_poly, &g_espl.path_pt_def.start_pt, p_end_pt);
    abs_lat_acc = DetermineLatAcc(&loop_quintic_poly, vel);

    /* save path if valid and "better" as previous found path */
    if ((abs_lat_acc < limit_lat_acc) && (*p_opt_saved_path_lat_acc > abs_lat_acc) && (p_end_pt->p.x <= x_max))
    {
        *p_opt_saved_path_lat_acc = abs_lat_acc;
        g_espl.ess_path.arbitrated_reference_poly = loop_quintic_poly;
        g_espl.path_pt_def.end_pt = *p_end_pt;
        *p_saved_path_valid = TRUE;
    }

     return abs_lat_acc;
}

/**
 * \brief Increases the planned y offset for path optimization.
 *
 * \param[inout] p_y_plan_ofs: Pointer to the planned y offset.
 * \param[in] abs_lat_acc: Absolute lateral acceleration.
 * \param[in] target_lat_acc: Target lateral acceleration.
 * \param[in] limit_lat_acc: Limit lateral acceleration.
 * \param[in] y_margin: Allowed margin in y direction.
 *
 * \details This function increases the planned y offset, effectively pushing the optimized path x position further
 *          away from the initial evasion point x position. This adjustment aims to reduce the lateral acceleration
 *          required to follow the path, bringing it closer to the target lateral acceleration. The increase
 *          is proportional to the difference between the current absolute lateral acceleration and the
 *          target, scaled by the available y margin.  A minimum increase factor is applied, which adapts
 *          dynamically based on the remaining y_margin to allow larger adjustments when the margin is small.
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void IncYPlanOfs(f32* p_y_plan_ofs, f32 abs_lat_acc, f32 target_lat_acc, f32 limit_lat_acc, f32 y_margin)
{
    f32 delta_lat_acc = limit_lat_acc - target_lat_acc;
    f32 y_ofs_fac= (delta_lat_acc > 0.01F) ? ((abs_lat_acc - target_lat_acc)/delta_lat_acc) : 1.0F;
    f32 y_inc_plan_ofs;
    f32 min_inc_fac;
    f32 min_ofs_fac = 0.25F;

    /* increase min offset factor threshold */
    if (y_margin < MIN_OFS_INC_FAC_MARGIN_THRES1)
    {
        min_inc_fac = (y_margin - MIN_OFS_INC_FAC_MARGIN_THRES1) / (MIN_OFS_INC_FAC_MARGIN_THRES2 - MIN_OFS_INC_FAC_MARGIN_THRES1);
        min_ofs_fac = MTLI_MinF32(MIN_OFS_INC_FAC_MAX_VAL ,min_ofs_fac + (min_inc_fac*(MIN_OFS_INC_FAC_MAX_VAL - MIN_OFS_INC_FAC_DEFAULT)));
    }

    (void)MTLI_LimitF32(&y_ofs_fac, min_ofs_fac, 1.0F);
    y_inc_plan_ofs = 0.25F * y_margin * y_ofs_fac;
    *p_y_plan_ofs += y_inc_plan_ofs;
    *p_y_plan_ofs = MTLI_MinF32(*p_y_plan_ofs, y_margin);
}

/**
 * \brief Decreases the planned y offset for path optimization.
 *
 * \param[inout] p_y_plan_ofs: Pointer to the planned y offset.
 * \param[in] path_len: Length of the path.
 * \param[in] evasion_pt_x: X-coordinate of the evasion point.
 * \param[in] x_margin: Allowed margin in x direction.
 *
 * \details This function reduces the planned y offset when the generated optimized path's x-coordinate exceeds the
 *          desired maximum length (evasion point x + allowed x_margin).  The reduction in y offset encourages
 *          subsequent path calculations to generate shorter paths. The decrease is proportional to how much
 *          the current path length exceeds the target length, scaled by the current y offset. This ensures
 *          that larger corrections are made when the path is significantly too long and the y offset is
 *          substantial, while avoiding excessive adjustments when the path is only slightly too long or when
 *          the y offset is already small. A minimum decrease of 0.1 is enforced to guarantee progress.
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void DecYPlanOfs(f32* p_y_plan_ofs, f32 path_len, f32 evasion_pt_x, f32 x_margin)
{
    f32 y_ofs_fac = (path_len - (evasion_pt_x + x_margin))/evasion_pt_x;
    f32 y_inc_plan_ofs = MTLI_MaxF32(0.1F, (*p_y_plan_ofs)*y_ofs_fac);
    *p_y_plan_ofs = *p_y_plan_ofs-y_inc_plan_ofs;
}

/**
 * \brief Determines the advanced optimized path for evasion.
 *
 * \param[in] p_evasion_pt: Pointer to the evasion point.
 * \param[in] p_lane: Pointer to the lane polynomial.
 * \param[in] vel: Ego vehicle velocity in m/s.
 * \param[in] x_margin: Allowed margin in x direction for optimization.
 * \param[in] y_margin: Allowed margin in y direction for optimization.
 * \param[in] search_range_fac: factor which define the x-length search range scaled with DTC
 * \return TRUE if a valid optimized path was found, FALSE otherwise.
 *
 * \details This function calculates an optimized evasion path that aims to minimize the required lateral acceleration
 *          while adhering to predefined safety margins from lane boundaries. It uses an iterative optimization approach,
 *          adjusting the lateral offset of the path's endpoint to find a balance between a comfortable lateral
 *          acceleration profile and staying within the allowed lane space.  The optimization process considers the
 *          ego vehicle's current velocity, the location of the evasion point (representing the initially desired
 *          maneuver), and the characteristics of the target lane.  It begins with an initial path calculation and
 *          then iteratively refines it.  If the initial path's lateral acceleration exceeds the target value, the
 *          function adjusts the path's y-offset to reduce acceleration.  The path is limited by configurable x and
 *          y margins and checked for validity in each iteration. If a valid optimized path is found within the
 *          specified margins and has a lower lateral acceleration than previously calculated paths, it's stored as
 *          the new best path.  The function also incorporates a "y constant mode" for situations where reducing the
 *          lateral offset further would violate boundaries. In this mode, the x-coordinate of the path's endpoint is
 *          maximized within the allowed margin, maintaining a constant y-offset relative to the evasion point.
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 1565}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T DetermineAdvOptPath(const struct GL2D_point_f32_S* p_evasion_pt,
                                  const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                                  f32 vel, f32 x_margin, f32 y_margin, f32 search_range_fac)
{
    struct GL2D_frame_f32_S end_pt;
    f32 abs_lat_acc;
    f32 deriv_y = 0.0F;
    f32 opt_saved_path_lat_acc = F32_MAX;
    f32 target_lat_acc = (f32)g_espl.mode_spec_cfg.target_lat_acc_dmps2 * 0.1F;
    f32 limit_lat_acc = (f32)g_espl.mode_spec_cfg.max_lat_acc_dmps2 * 0.1F;
    f32 y_plan_ofs = 0.0F;
    u8 i = 0U;
    bool_T is_opt_act;
    bool_T corr_flag;
    bool_T opt_path_valid = FALSE;
    bool_T plan_ofs_decreased = FALSE;
    bool_T act_y_const_mode = FALSE;

    /* init path calculation without optimization */
    corr_flag = MTLI_EvalDerivPoly3rdDegF32(&deriv_y, p_lane, p_evasion_pt->x);
    end_pt.angle_rad = MTLI_AtanF32Rad(deriv_y);
    end_pt.p = *p_evasion_pt;

    abs_lat_acc = NewOptPathUpdate(&end_pt, &opt_saved_path_lat_acc, &opt_path_valid, limit_lat_acc, vel, p_evasion_pt->x + x_margin);

    /* save debug data - initial max. lat. acc. of initial path without optimization */
#ifdef XESPL_DBG_ENABLE
    g_espl.dbg_data.opt_init_lat_acc_10th_mps2 = (u8)(abs_lat_acc*10.0F);
#endif

    /* opimization required pre calculations */
    is_opt_act = abs_lat_acc > target_lat_acc;
    if(is_opt_act)
    {
        IncYPlanOfs(&y_plan_ofs,abs_lat_acc,target_lat_acc,limit_lat_acc,y_margin);
    }

    /* path optimization loop */
    while(is_opt_act)
    {
        /* determine optimized path end point */
        CalcOptPath(&end_pt, p_lane, p_evasion_pt, g_espl.path_pt_def.start_pt.p.x, y_plan_ofs, search_range_fac);

        /* determine optimized path and check lat.acc max.length and compare with previous found opt. path */
        abs_lat_acc = NewOptPathUpdate(&end_pt, &opt_saved_path_lat_acc, &opt_path_valid, limit_lat_acc, vel, p_evasion_pt->x + x_margin);

        /* analyse optimized path of current loop and determine input next loop or finish */
        if ((i<(MAX_OPT_LOOPS-1U)) && (opt_saved_path_lat_acc > target_lat_acc))
        {
            /* update y_margin */
            if(end_pt.p.x >(p_evasion_pt->x + x_margin))
            {
                if (abs_lat_acc < limit_lat_acc)
                {
                    /* reduce y_margin because goal position is out of longi-pos limit */
                    DecYPlanOfs(&y_plan_ofs, end_pt.p.x, p_evasion_pt->x, x_margin);
                    plan_ofs_decreased = TRUE;
                    /* when offset decreasing archieve zero activate y constant mode planning */
                    if (0.0F > y_plan_ofs)
                    {
                        act_y_const_mode = TRUE;
                        is_opt_act = FALSE;
                    }
                }
                else
                {
                    /*no path which fullfill the lat limit can be found */
                    is_opt_act = FALSE;
                }
            }
            else
            {
                /* increase y_plan_ofs */
                if (FALSE == plan_ofs_decreased)
                {
                    IncYPlanOfs(&y_plan_ofs,abs_lat_acc,target_lat_acc,limit_lat_acc,y_margin);
                }
                else
                {
                    /*no further increasing of the y-shift when previous opt. round decreased the shift */
                    is_opt_act = FALSE;
                }
            }
        }
        else
        {
            /* stop optimization loops based on max loop reached for path found which is below the target lat. acc. */
            is_opt_act = FALSE;
        }

        i++;
    }

    if (act_y_const_mode)
    {
        /* in y constant mode the y position from collision point will taken with the maximum x_margin position */
        end_pt.p.x = p_evasion_pt->x + x_margin;
        end_pt.p.y = p_evasion_pt->y;
        end_pt.angle_rad = ((3.0F * p_lane->a) * (end_pt.p.x*end_pt.p.x)) + (2.0F * (p_lane->b * end_pt.p.x)) + p_lane->c;

        /* determine optimized path and check lat.acc max.length and compare with previous found opt. path */
        abs_lat_acc = NewOptPathUpdate(&end_pt, &opt_saved_path_lat_acc, &opt_path_valid, limit_lat_acc, vel, p_evasion_pt->x + x_margin);

        /* i is used as debug information - here use additional 100 to mark y constant mode planning as final trial */
        i += 100U;
    }

    /* save debug data - lat. acc. of found opt path or if no valid path found the last optimization trial */
#ifdef XESPL_DBG_ENABLE
    g_espl.dbg_data.max_lat_acc_10th_mps2 = (opt_path_valid)? (u8)(opt_saved_path_lat_acc*10.0F) : (u8)(abs_lat_acc*10.0F);
    g_espl.dbg_data.opt_nb_steps = i;
#endif

    return opt_path_valid && corr_flag;
}

/**
 * \brief Updates the optimization margins for advanced path planning.
 *
 * \param[inout] p_x_opt_margin: Pointer to the x optimization margin.
 * \param[inout] p_y_opt_margin: Pointer to the y optimization margin.
 * \param[in] p_evasion_pt: Pointer to the evasion point.
 * \param[in] p_limit_lane: Pointer to the limiting lane boundary.
 * \param[in] right_steering_possible: Flag indicating if right steering is possible.
 * \return TRUE if the update was successful, FALSE otherwise.
 *
 * \details This function check the y margin at the x optimization margin point and if lower as at the collision point reduce the y optimization margin
 *          In case of strong reducing of the y margin the function reduce the x optimization margin to find a balance x/y optimization margin
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T UpdateAdvOptMargins(f32* p_x_opt_margin,f32* p_y_opt_margin, const struct GL2D_point_f32_S* p_evasion_pt,
                               const struct CASP_boundary_S* p_limit_lane, bool_T right_steering_possible)
{
    struct GL2D_point_f32_S end_pt;
    f32 min_dist_to_line;
    f32 y_margin_end;
    f32 tmp_y_pos;
    bool_T retval = TRUE;

    end_pt.x = p_evasion_pt->x + *p_x_opt_margin;
    end_pt.y = p_evasion_pt->y;
    y_margin_end = DetLaneBasedYMargin(&end_pt, &p_limit_lane->polynomial, g_espl.coll_data.lane_safety_margin_cm, right_steering_possible);

    /* in case the margin getting smaller after collision point -> x,y margin will be reduced */
    if ((OPT_PATH_Y_END_MARGIN_FAC * (*p_y_opt_margin)) > y_margin_end)
    {
        min_dist_to_line = (((f32)g_espl.p_variant_config->veh_dimensions.vehicle_width_cm * 0.5F)
                            + (f32)g_espl.coll_data.lane_safety_margin_cm)
                           * MTLI_CM_TO_M_F32;
        tmp_y_pos = (*p_y_opt_margin * OPT_PATH_Y_END_MARGIN_FAC) + min_dist_to_line;
        tmp_y_pos = ((right_steering_possible) ? -tmp_y_pos : tmp_y_pos) + p_evasion_pt->y;
        end_pt.x = SearchPolyXPosByGivenY(&p_limit_lane->polynomial, tmp_y_pos, p_evasion_pt->x, end_pt.x);
        *p_x_opt_margin = end_pt.x - p_evasion_pt->x;
        y_margin_end = DetLaneBasedYMargin(&end_pt, &p_limit_lane->polynomial, g_espl.coll_data.lane_safety_margin_cm, right_steering_possible);
        retval = 0.0F <= y_margin_end;
    }

    /* merge y margin at collision point and at end x position of the planning window */
    *p_y_opt_margin = MTLI_MinF32(*p_y_opt_margin,y_margin_end);

    return retval;
}


/**
 * \brief Calculates initial path when maneuver is triggered
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 882}
 * \req{30170_SWReqSpec_ADSP_Planning, 206}
 * \req{30170_SWReqSpec_ADSP_Planning, 1560}
 * \req{30170_SWReqSpec_ADSP_Planning, 1561}
 * \req{30170_SWReqSpec_ADSP_Planning, 887}
 * \req{30170_SWReqSpec_ADSP_Planning, 2053}
 * \req{30170_SWReqSpec_ADSP_Planning, 2054}
 * \req{30170_SWReqSpec_ADSP_Planning, 2055}
 * \req{30170_SWReqSpec_ADSP_Planning, 209}
 * \req{30170_SWReqSpec_ADSP_Planning, 1099}
 * \req{30170_SWReqSpec_ADSP_Planning, 1172}
 * \req{30170_SWReqSpec_ADSP_Planning, 1564}
 * \req{30170_SWReqSpec_ADSP_Planning, 2056}
 * \req{30170_SWReqSpec_ADSP_Planning, 2058}
 * \req{30170_SWReqSpec_ADSP_Planning, 2059}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void PlanInitialPath(const struct ESPL_input_S *p_input)
{
    enum CASP_emer_steer_mode_E op_mode = (0U != g_espl.config.is_test_mode) ? CASP_ESM_ESS : p_input->emer_func_plan_input->operation_mode;
    bool_T retval = TRUE;
   
    /* set emergency specific configuration */
    retval = SetEmerSpecConfig(&g_espl.config, op_mode, &g_espl.mode_spec_cfg);
    UpdateBlockingId(retval,15U);

    if  (retval && (CASP_SIDE_UNKNOWN != p_input->emergency_function_status->evasion_direction))
    {
        const struct CASP_boundary_S* p_align_lane = NULL;
        const struct CASP_boundary_S* p_limit_lane = NULL;
        struct CASP_boundary_S limit_lane;
        struct GL2D_point_f32_S coll_evasion_pt = {0.0F, 0.0F};
        const struct CASP_collision_target_S* p_coll_trgt = p_input->collision_target_info;
        f32 deriv_y = 0.0F;
        f32 coll_dist;
        f32 coll_lane_ang;
        f32 path_based_opt_margin_limit;
        f32 y_opt_margin = 0.0F;
        f32 x_opt_margin = p_input->host_state_gen->velocity_long_mps*((f32)g_espl.config.time_after_coll_traj_ends_10th_s*0.1F);
        f32 evasion_dir = 1.0F;
        f32 search_range_fac, abs_coll_pt_y;
        f32 left_limit_y_shift= 0.0F;
        f32 left_limit_y_shift2 = 0.0F;
        f32 tmp_x_pos, tmp_y_pos;
        f32 y_opt_margin_reduction;
        u16 distance_to_bumper_cm;
        u16 lat_disp_y_limit_cm = U16_MAX;
        si16 delta_safety_margin_cm;
        u8 boundary_idx[4] = LEFT_BD_IDX_ARRAY;
        u8 boundary_idx_right[4] = RIGHT_BD_IDX_ARRAY;
        u8 idx_limit_line;
        bool_T right_steering_possible = (CASP_SIDE_RIGHT == p_input->emergency_function_status->evasion_direction);
        bool_T act_adapt_limit_lane = FALSE;
        
        g_espl.coll_data.road_edge_act = (CASP_ESM_ESS_NO_ROAD_EDGE == op_mode) && (0U != p_input->emer_func_plan_input->max_allow_lat_disp_no_lanes_cm);
        g_espl.coll_data.is_head_on_trgt =p_input->emer_func_plan_input->is_headon_target;
        
        /* determine lat_disp_y_limit_cm */
        if (g_espl.coll_data.is_head_on_trgt)
        {
            lat_disp_y_limit_cm = (CASP_ESM_AES_IN_LANE == op_mode) ? ((u16)g_espl.config.aes_head_on_max_lat_disp_dm * 10U) : ((u16)g_espl.config.ess_head_on_max_lat_disp_dm * 10U);
        }
        if (g_espl.coll_data.road_edge_act)
        {
            lat_disp_y_limit_cm = MTLI_MinU16(lat_disp_y_limit_cm, p_input->emer_func_plan_input->max_allow_lat_disp_no_lanes_cm);
        }
        lat_disp_y_limit_cm += g_espl.p_variant_config->veh_dimensions.vehicle_width_cm / 2U;

        /* check free space from CV interface */
        if(CASP_ESM_AES_IN_LANE == op_mode)
        {
            u16 free_path_dist_cm = (right_steering_possible) ? p_input->aes_ess_free_path->free_path_to_right_cm : p_input->aes_ess_free_path->free_path_to_left_cm;
            retval = retval && ((f32)free_path_dist_cm > (p_input->host_state_gen->velocity_long_mps * MTLI_M_TO_CM_F32 * MIN_TIME_IN_FREE_SPACE));
            UpdateBlockingId(retval,16U);
        }

         /* limit serach range factor which is initial based on x position*/
        search_range_fac = (p_coll_trgt->distance_to_collision_cm > 0) ? (x_opt_margin / ((f32)p_coll_trgt->distance_to_collision_cm* MTLI_CM_TO_M_F32)) : 1.0F;
        (void)MTLI_LimitF32(&search_range_fac, 1.0F, 2.0F);

        /* limit x_margin ro advanced optimization planning algo - collision point can only in the 2nd and 3rd third of the path */
        x_opt_margin = MTLI_MinF32(x_opt_margin, (f32)p_coll_trgt->distance_to_collision_cm * (search_range_fac * MTLI_CM_TO_M_F32));

        /* Reset reference points */
        (void)memset(&g_espl.path_pt_def, 0, sizeof(g_espl.path_pt_def));
        g_espl.path_pt_def.start_pt.p.x = g_espl.ref_ctrl_pos;

        /* check if the collsion object is not to close */
        if (0U == g_espl.config.is_test_mode)
        {
            retval = (p_coll_trgt->distance_to_collision_cm < MIN_START_COLL_DIST_CM) ? FALSE : retval;
        }
        else
        {
            retval = (g_espl.config.test_dtc_cm < (u16)MIN_START_COLL_DIST_CM) ? FALSE : retval;
        }
        UpdateBlockingId(retval,10U);

        /* determine goal distance */
        distance_to_bumper_cm = g_espl.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm
                                + g_espl.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm;
        if (0U == g_espl.config.is_test_mode)
        {
            coll_dist = ((f32)distance_to_bumper_cm + (f32)p_coll_trgt->distance_to_collision_cm) * MTLI_CM_TO_M_F32;
        }
        else
        {
            coll_dist = ((f32)distance_to_bumper_cm + (f32)g_espl.config.test_dtc_cm) * MTLI_CM_TO_M_F32;
        }

        /* choose boundary index array correct for the avoidance direction */
        if(right_steering_possible)
        {
            boundary_idx[0] = boundary_idx_right[0];
            boundary_idx[1] = boundary_idx_right[1];
            boundary_idx[2] = boundary_idx_right[2];
            boundary_idx[3] = boundary_idx_right[3];
            retval = retval && (CASP_ALT_ONCOMING_LANE != p_input->road_model->adj_lane_type_right);
        }
        else
        {
            retval = retval && (CASP_ALT_ONCOMING_LANE != p_input->road_model->adj_lane_type_left);
            evasion_dir = -1.0F;
        }
        UpdateBlockingId(retval,5U);

        /* check potencial collision in adjacent lane */
        retval = retval && (!p_input->emergency_function_status->adj_lane_pot_coll_detected);
        UpdateBlockingId(retval,6U);

        /* check usability of lane marker */
        if (g_espl.coll_data.road_edge_act)
        {
            retval = retval && IsBoundaryUseable(&p_input->road_model->boundaries[boundary_idx[3U]],coll_dist);
            if (retval)
            {
                p_align_lane = &p_input->road_model->boundaries[boundary_idx[3U]];
                p_limit_lane = p_align_lane;
                /*x length for optimized planning will be limited to detect limit lane length */
                x_opt_margin = MTLI_MinF32(x_opt_margin, (f32)p_limit_lane->unextended_detect_end_m);

            }
            g_espl.coll_data.lane_safety_margin_cm = MTLI_MaxSi16((si16)g_espl.config.adj_lane_safety_margin_dm * CONV_DM_TO_CM, ROAD_EDGE_SAFETY_MARGIN_CM);
            UpdateBlockingId(retval,13U);
        }
        else
        {
            retval = retval && IsBoundaryUseable(&p_input->road_model->boundaries[boundary_idx[1]],coll_dist);
            if(CASP_ESM_AES_IN_LANE == op_mode)
            {
                idx_limit_line = 1U;
                g_espl.coll_data.is_limit_road_edge = FALSE;
                g_espl.coll_data.lane_safety_margin_cm = MTLI_MaxSi16((si16)g_espl.config.lane_safety_margin_dm * CONV_DM_TO_CM, 0);
            }
            else if (CASP_LQ_VIRTUAL == p_input->road_model->boundaries[boundary_idx[2]].quality)
            {
                /*in case of LL(RR) line is virtual take the lane boundary as limit line*/
                idx_limit_line = 3U;
                g_espl.coll_data.is_limit_road_edge = TRUE;
                g_espl.coll_data.lane_safety_margin_cm = MTLI_MaxSi16((si16)g_espl.config.adj_lane_safety_margin_dm * CONV_DM_TO_CM, ROAD_EDGE_SAFETY_MARGIN_CM);
            }
            else
            {
                idx_limit_line = 2U;
                g_espl.coll_data.is_limit_road_edge = FALSE;
                g_espl.coll_data.lane_safety_margin_cm = MTLI_MaxSi16((si16)g_espl.config.adj_lane_safety_margin_dm * CONV_DM_TO_CM, 0);
            }
            retval = retval && IsBoundaryUseable(&p_input->road_model->boundaries[boundary_idx[idx_limit_line]],coll_dist);
            UpdateBlockingId(retval,2U);
            if (retval)
            {
                p_align_lane = &p_input->road_model->boundaries[boundary_idx[1U]];
                p_limit_lane = &p_input->road_model->boundaries[boundary_idx[idx_limit_line]];
                /*x length for optimized planning will be limited to detect limit lane length */
                x_opt_margin = MTLI_MinF32(x_opt_margin, (f32)p_limit_lane->unextended_detect_end_m);
            }
        }

        /* determine goal point for the relevant side */
        retval = retval && MTLI_EvalDerivPoly3rdDegF32(&deriv_y, &p_align_lane->polynomial, coll_dist);
        if (retval)
        {
            coll_lane_ang = MTLI_AtanF32Rad(deriv_y);
            GetGoalPtsFromTube(&coll_evasion_pt, p_coll_trgt, coll_lane_ang, g_espl.coll_data.is_head_on_trgt, right_steering_possible);
            g_espl.coll_data.dist_to_coll_evasion_pt = coll_evasion_pt.x;
        }
        UpdateBlockingId(retval,7U);

        /* determine limit lane for no lane mode */
        if (g_espl.coll_data.road_edge_act || g_espl.coll_data.is_head_on_trgt)
        {
            retval = retval && MTLI_EvalPoly3rdDegF32(&left_limit_y_shift, &p_limit_lane->polynomial, coll_evasion_pt.x);
            left_limit_y_shift = -left_limit_y_shift * evasion_dir;

            if (retval)
            {
                delta_safety_margin_cm = g_espl.coll_data.lane_safety_margin_cm - LAT_DISP_SAFETY_MARGIN_CM;
                tmp_y_pos = ((f32)lat_disp_y_limit_cm + (f32)delta_safety_margin_cm) * MTLI_CM_TO_M_F32;
                g_espl.coll_data.lat_disp_limit_corr_y_shift = MTLI_MaxF32(0.0F, left_limit_y_shift - tmp_y_pos);
                g_espl.coll_data.lat_disp_limit_corr_y_shift *= -evasion_dir;
                limit_lane = *p_limit_lane;
                limit_lane.polynomial.d -= g_espl.coll_data.lat_disp_limit_corr_y_shift;
                /* determine if limit lane needs further adapation -> based on determined y_opt_margin */
                retval = MTLI_EvalPoly3rdDegF32(&left_limit_y_shift2, &p_limit_lane->polynomial, coll_evasion_pt.x + x_opt_margin);
                left_limit_y_shift2 = -left_limit_y_shift2 * evasion_dir;
                act_adapt_limit_lane =  left_limit_y_shift2 > left_limit_y_shift;
                p_limit_lane = &limit_lane;
            }
            UpdateBlockingId(retval,14U);
        }

        /* limit boundary check */
        if (retval)
        {
            y_opt_margin = DetLaneBasedYMargin(&coll_evasion_pt, &p_limit_lane->polynomial, g_espl.coll_data.lane_safety_margin_cm, right_steering_possible);

            /* optimisation margin will be extra limited by y-shift and start orientation of evasion path + consider a minimum possible optimization margin */
            path_based_opt_margin_limit = MTLI_MaxF32(deriv_y * coll_evasion_pt.x * evasion_dir * 0.25F, MTLI_AbsF32(coll_evasion_pt.y)*search_range_fac);
            path_based_opt_margin_limit = MTLI_MaxF32(0.2F, path_based_opt_margin_limit);
            y_opt_margin = MTLI_MinF32(y_opt_margin, path_based_opt_margin_limit);

            retval = 0.0F <= y_opt_margin;
            UpdateBlockingId(retval,3U);
        }

        /* update limit lane to keep some margin for advanced optimization planning */
        if (act_adapt_limit_lane)
        {
            y_opt_margin_reduction = y_opt_margin * OPT_PATH_Y_END_MARGIN_FAC;
            y_opt_margin -= y_opt_margin_reduction;
            g_espl.coll_data.lat_disp_limit_corr_y_shift -= y_opt_margin * evasion_dir;
            limit_lane.polynomial.d += (y_opt_margin_reduction * evasion_dir);
            /* adapt x_opt_margin to be sure that max_allow_lat_disp_no_lanes_cm will be respected */
            tmp_y_pos = ((f32)lat_disp_y_limit_cm+ (f32)g_espl.coll_data.lane_safety_margin_cm) * MTLI_CM_TO_M_F32;
            tmp_x_pos = SearchPolyXPosByGivenY(&limit_lane.polynomial, -tmp_y_pos * evasion_dir, coll_evasion_pt.x, coll_evasion_pt.x + x_opt_margin);
            x_opt_margin  = MTLI_MinF32(x_opt_margin,tmp_x_pos - coll_evasion_pt.x);
        }

        /* update y_opt_margin and x_opt_margin with considering of given limit lane with considering the possible end point after DTC */
        retval = retval && UpdateAdvOptMargins(&x_opt_margin, &y_opt_margin, &coll_evasion_pt, p_limit_lane, right_steering_possible);
        UpdateBlockingId(retval,11U);

        /* limit search range factor additional based on y-position */
        abs_coll_pt_y = MTLI_AbsF32(coll_evasion_pt.y);
        search_range_fac = MTLI_IsZeroF32(abs_coll_pt_y) ? search_range_fac : MTLI_MinF32(search_range_fac, y_opt_margin/abs_coll_pt_y);
        (void)MTLI_LimitF32(&search_range_fac, 1.0F, 2.0F);

        /* evasion path planning */
        retval = retval && DetermineAdvOptPath(&coll_evasion_pt, &p_align_lane->polynomial,
                                               p_input->host_state_gen->velocity_long_mps, x_opt_margin, y_opt_margin, search_range_fac);
        UpdateBlockingId(retval,4U);

        /* save end point y position relative to reference lane */
        if (1U == g_espl.config.is_test_mode)
        {
            retval = retval && MTLI_EvalPoly3rdDegF32(&g_espl.y_dist_to_align_lane, &p_align_lane->polynomial, g_espl.path_pt_def.end_pt.p.x);
            g_espl.y_dist_to_align_lane -= g_espl.path_pt_def.end_pt.p.y;
            UpdateBlockingId(retval,8U);
        }

        /* save position of collision point relative to align lane */
        retval = retval && MTLI_EvalPoly3rdDegF32(&g_espl.y_coll_pt_to_align_lane, &p_align_lane->polynomial, coll_evasion_pt.x);
        g_espl.y_coll_pt_to_align_lane -= coll_evasion_pt.y;
        UpdateBlockingId(retval,12U);

        /*calculation of addition initial data of the triggered ESS maneuver */
        g_espl.coll_data.id =  p_coll_trgt->track_id;
        g_espl.coll_data.is_avoid_dir_right = right_steering_possible;
        g_espl.coll_data.last_valid_timestamp_us = p_input->host_state_gen->timestamp_us;
        g_espl.is_return_ctrl = FALSE;
        g_espl.is_path_extension_triggered = FALSE;
        g_espl.update_state = 1U;

        g_espl.lane_cross_data.is_ref_lane_shifted = FALSE;
    }
    else
    {
        retval = FALSE;
        UpdateBlockingId(retval,1U);
    }

    /* Set general data */
    g_espl.ess_path.valid = retval;
    g_espl.emergency_steering_active = retval;
}

/**
 * \brief Determine ego motion compensation transformation for a polynomial path in start-end point definition
 *
 * \param[inout] p_poly_pt_def polynomial path in start-end point definition
 * \param[in] p_trafo transformation of the ego motion
 * \param[in] p_poly polynomial path of previous cycle
 * \param[in] update_state state of the update phase
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void PolyLineEgoMotionCompensation(struct espl_poly_pt_def_S* p_poly_pt_def,
                                          const struct GL2D_frame_f32_S* p_trafo,
                                          const struct CASP_lat_plan_quintic_poly_S* p_poly,
                                          u8 update_state)
{
    /* transformation of start end goal position to new ego vehicle coordinates */
    InvertTrafoFrameF32(&p_poly_pt_def->end_pt,p_trafo);
    if ((3U != update_state) && (1U != update_state))
    {
        InvertTrafoFrameF32(&p_poly_pt_def->start_pt,p_trafo);
    }
    if (1U != update_state)
    {
        InvertTrafoFrameF32(&p_poly_pt_def->extend_pt,p_trafo);
    }

    /* update polynom to zero position */
    if (1U==update_state)
    {
        p_poly_pt_def->start_pt.p.x = g_espl.ref_ctrl_pos + p_trafo->p.x;
        p_poly_pt_def->start_pt.p.y = DetermineDataFromPoly(p_poly, 3, p_poly_pt_def->start_pt.p.x,LC_POLY_OUT_YPOS);
        p_poly_pt_def->start_pt.angle_rad = DetermineDataFromPoly(p_poly, 3, p_poly_pt_def->start_pt.p.x,LC_POLY_OUT_ANG);
        InvertTrafoFrameF32(&p_poly_pt_def->start_pt,p_trafo);
    }
}


/**
 * \brief Calculates path update after maneuver was triggered
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 883}
 * \req{30170_SWReqSpec_ADSP_Planning, 1565}
 * \req{30170_SWReqSpec_ADSP_Planning, 1563}
 * \req{30170_SWReqSpec_ADSP_Planning, 892}
 * \req{30170_SWReqSpec_ADSP_Planning, 893}
 * \req{30170_SWReqSpec_ADSP_Planning, 1173}
 * \req{30170_SWReqSpec_ADSP_Planning, 1573}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void UpdatePath(const struct ESPL_input_S *p_input)
{
    struct CASP_lat_plan_quintic_poly_S* p_ext_poly;
    struct GL2D_frame_f32_S ego_motion_est = {0};
    const struct CASP_boundary_S* p_align_lane;
    const struct CASP_boundary_S* p_limit_lane;
    struct CASP_boundary_S limit_lane;
    struct GL2D_point_f32_S coll_evasion_pt;
    f32 deriv_y = 0.0F;
    f32 dev_y, dev_ang;
    f32 y_margin;
    f32 tmp_y_to_align_lane = 0.0F;
    f32 delta_y_update;
    f32 inc_fac;
    f32 abs_lat_acc = 0.0F;
    f32 tmp_y_dist_to_align_lane;
    u32 delta_time;
    u8 boundary_idx[4] = LEFT_BD_IDX_ARRAY;
    u8 boundary_idx_right[4] = RIGHT_BD_IDX_ARRAY;
    u8 idx_limit_line;
    bool_T retval = TRUE;
    bool_T is_boundary_usable;

    /* detect lane crossing */
    CalcLaneCrossingData(&p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L],
                         &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R],
                         g_espl.coll_data.is_avoid_dir_right);

    /* choose boundary index array correct for the avoidance direction */
    if(g_espl.coll_data.is_avoid_dir_right)
    {
        boundary_idx[0U] = boundary_idx_right[0U];
        boundary_idx[1U] = boundary_idx_right[1U];
        boundary_idx[2U] = boundary_idx_right[2U];
        boundary_idx[3U] = boundary_idx_right[3U];
    }

    /* select(build) align and limit lanes */
    if(g_espl.coll_data.road_edge_act)
    {
        /* special case on lane - here all lines will be derived from boundary lane */
        p_align_lane = &p_input->road_model->boundaries[boundary_idx[3U]];
        limit_lane = p_input->road_model->boundaries[boundary_idx[3U]];
        limit_lane.polynomial.d -= g_espl.coll_data.lat_disp_limit_corr_y_shift;
        p_limit_lane = &limit_lane;
    }
    else
    {
        /* select correct lanes dependent from avoid direction and possible reference lane shift */
        if(g_espl.lane_cross_data.is_ref_lane_shifted)
        {
            idx_limit_line = (g_espl.coll_data.is_limit_road_edge) ? 3U : 1U;
            p_align_lane = &p_input->road_model->boundaries[boundary_idx[0U]];
            p_limit_lane = &p_input->road_model->boundaries[boundary_idx[idx_limit_line]];
        }
        else
        {
            idx_limit_line = (g_espl.coll_data.is_limit_road_edge) ? 3U : 2U;
            p_align_lane = &p_input->road_model->boundaries[boundary_idx[1U]];
            p_limit_lane = &p_input->road_model->boundaries[boundary_idx[idx_limit_line]];
        }
    }

    /* update state determination (update state can only increase) */
    if ((g_espl.path_pt_def.end_pt.p.x < g_espl.ref_ctrl_pos) || (3U == g_espl.update_state))
    {
        g_espl.update_state = 3U;
    }
    else if ((g_espl.coll_data.dist_to_coll_evasion_pt < (p_input->host_state_gen->velocity_long_mps * MIN_TTC_FOR_COL_TA_UP)) || (2U == g_espl.update_state))
    {
        g_espl.update_state = 2U;
    }
    else
    {
        g_espl.update_state = 1U;
    }

    /* determined egomotion compensation */
    EgoMotionEstimation(p_input->host_state_gen,  &ego_motion_est);

    /* compensate current path with ego motion estimation */
    PolyLineEgoMotionCompensation(&g_espl.path_pt_def,&ego_motion_est, &g_espl.ess_path.arbitrated_reference_poly, g_espl.update_state);
    g_espl.coll_data.dist_to_coll_evasion_pt -=ego_motion_est.p.x;

    /* align orientation with current lane boundary*/
    is_boundary_usable = IsBoundaryUseable(p_align_lane, g_espl.path_pt_def.end_pt.p.x);
    if (is_boundary_usable)
    {
        /* use for goal orientation from current lane boundary */
        retval = MTLI_EvalDerivPoly3rdDegF32(&deriv_y, &p_align_lane->polynomial, g_espl.path_pt_def.end_pt.p.x);
        g_espl.path_pt_def.end_pt.angle_rad = MTLI_AtanF32Rad(deriv_y);
        UpdateBlockingId(retval,103U);
    }

    /* block for update state 1(only evasion path) and 2(evasion + extension path) */
    if (3U != g_espl.update_state) /* state == 1 or 2 */
    {
        /*in state 1 goal end position can be adapted */
        if (1U == g_espl.update_state)
        {
            if (0U == g_espl.config.is_test_mode)
            {
                /* update goal position to current collision target */
                if (!p_input->collision_target_info->is_collision_target_lost)
                {
                    /* increase end_pt_y when collision target with updated detection rise stronger in evasion direction */
                    GetGoalPtsFromTube(&coll_evasion_pt, p_input->collision_target_info, g_espl.path_pt_def.end_pt.angle_rad, g_espl.coll_data.is_head_on_trgt, g_espl.coll_data.is_avoid_dir_right);
                    g_espl.coll_data.last_valid_timestamp_us = p_input->host_state_gen->timestamp_us;

                    /* only update to new position of collision target possible, when limit boundary lane is usable */
                    is_boundary_usable = retval && IsBoundaryUseable(p_limit_lane, coll_evasion_pt.x);
                    if (is_boundary_usable)
                    {
                        retval = retval && MTLI_EvalPoly3rdDegF32(&tmp_y_to_align_lane, &p_align_lane->polynomial, coll_evasion_pt.x);
                        tmp_y_to_align_lane -= coll_evasion_pt.y;
                        delta_y_update = tmp_y_to_align_lane - g_espl.y_coll_pt_to_align_lane;
                        if(g_espl.coll_data.is_avoid_dir_right)
                        {
                            delta_y_update = MTLI_MaxF32(0.0F,delta_y_update);
                        }
                        else
                        {
                            delta_y_update = MTLI_MinF32(0.0F,delta_y_update);
                        }
                        /* update collision point reference */
                         g_espl.y_coll_pt_to_align_lane += delta_y_update;
                        /* update only the endpoint for the extra shift of the coll. target (*inc_fac) will not completely garantuee to pass the object with the configured safety margin
                           -> further improvement maybe possible */
                        inc_fac = g_espl.path_pt_def.end_pt.p.x / coll_evasion_pt.x;
                        (void)MTLI_LimitF32(&inc_fac,1.0F, 1.75F);
                        g_espl.path_pt_def.end_pt.p.y -= (delta_y_update*inc_fac);
                        g_espl.y_dist_to_align_lane += (delta_y_update*inc_fac);
                        g_espl.coll_data.dist_to_coll_evasion_pt = coll_evasion_pt.x;
                    }

                }
                else
                {
                    delta_time = p_input->host_state_gen->timestamp_us - g_espl.coll_data.last_valid_timestamp_us;
                    if (delta_time > ((u32)g_espl.config.keep_last_valid_trgt_pos_10th_s*100000U))
                    {
                        retval = FALSE;
                        UpdateBlockingId(retval,104U);
                    }
                }
            }
            else
            {
                /* in test mode align position to lane marker */
                if (is_boundary_usable)
                {
                    retval = MTLI_EvalPoly3rdDegF32(&g_espl.path_pt_def.end_pt.p.y, &p_align_lane->polynomial, g_espl.path_pt_def.end_pt.p.x) && retval;
                    g_espl.path_pt_def.end_pt.p.y -= g_espl.y_dist_to_align_lane;
                    UpdateBlockingId(retval,108U);
                }
            }
        }

        /* check with next boundary is tolerance fullfilled */
        is_boundary_usable = retval && IsBoundaryUseable(p_limit_lane, g_espl.path_pt_def.end_pt.p.x);
        if (is_boundary_usable)
        {
            /* only lane base check when boundary is usable */
            y_margin = DetLaneBasedYMargin(&g_espl.path_pt_def.end_pt.p, &p_limit_lane->polynomial,
                                          (si16)g_espl.coll_data.lane_safety_margin_cm - UPDATE_EXTRA_Y_TOL_MARGIN, g_espl.coll_data.is_avoid_dir_right);
            retval = (0.0F <= y_margin) && retval;
            UpdateBlockingId(retval,105U);
        }

        DeterminePoly3rdOrder(&g_espl.ess_path.arbitrated_reference_poly,&g_espl.path_pt_def.start_pt,&g_espl.path_pt_def.end_pt);

        /* update diff goal position to align road lane */
        if (0U == g_espl.config.is_test_mode)
        {
            is_boundary_usable = IsBoundaryUseable(p_align_lane, g_espl.path_pt_def.end_pt.p.x);
            if (is_boundary_usable)
            {
                retval = MTLI_EvalPoly3rdDegF32(&g_espl.y_dist_to_align_lane, &p_align_lane->polynomial, g_espl.path_pt_def.end_pt.p.x) && retval;
                g_espl.y_dist_to_align_lane -= g_espl.path_pt_def.end_pt.p.y;
            }
            UpdateBlockingId(retval,106U);
        }

        p_ext_poly = &g_espl.ess_path.secondary_reference_poly;
    }
    /* state == 3 */
    else
    {
        p_ext_poly = &g_espl.ess_path.arbitrated_reference_poly;
    }

    /* set extension point */
    if(1U != g_espl.update_state)
    {

        is_boundary_usable = IsBoundaryUseable(p_align_lane, g_espl.path_pt_def.end_pt.p.x+5.0F);
        if (is_boundary_usable)
        {
            g_espl.path_pt_def.extend_pt.p.x = g_espl.path_pt_def.end_pt.p.x + (p_input->host_state_gen->velocity_long_mps * PATH_EXTENTION_TIME);
            g_espl.path_pt_def.extend_pt.p.x = MTLI_MinF32((f32)p_align_lane->unextended_detect_end_m,g_espl.path_pt_def.extend_pt.p.x);
            retval = MTLI_EvalPoly3rdDegF32(&g_espl.path_pt_def.extend_pt.p.y, &p_align_lane->polynomial, g_espl.path_pt_def.extend_pt.p.x) && retval;
            g_espl.path_pt_def.extend_pt.p.y -= g_espl.y_dist_to_align_lane;
            retval = MTLI_EvalDerivPoly3rdDegF32(&g_espl.path_pt_def.extend_pt.angle_rad, &p_align_lane->polynomial, g_espl.path_pt_def.extend_pt.p.x) && retval;
            UpdateBlockingId(retval,107U);

            /* check if distance to align lane of end point and extension path is in similar range */
            retval = MTLI_EvalPoly3rdDegF32(&tmp_y_dist_to_align_lane, &p_align_lane->polynomial, g_espl.path_pt_def.end_pt.p.x) && retval;
            tmp_y_dist_to_align_lane -= g_espl.path_pt_def.end_pt.p.y;
            if(ALIGN_LANE_JUMP_TOL < MTLI_AbsF32(g_espl.y_dist_to_align_lane - tmp_y_dist_to_align_lane))
            {
                retval = FALSE;
            }
            UpdateBlockingId(retval,111U);
        }
        else if(2U == g_espl.update_state)
        {
            /* set extend point only in state 2 without boundary information to pure straight extension of end point, in state 3 in case
               of no valid boundary the extension point will be only egomotion transformed */
            g_espl.path_pt_def.extend_pt.p.x = g_espl.path_pt_def.end_pt.p.x + (p_input->host_state_gen->velocity_long_mps * PATH_EXTENTION_TIME);
            g_espl.path_pt_def.extend_pt.angle_rad = g_espl.path_pt_def.end_pt.angle_rad;
            g_espl.path_pt_def.extend_pt.p.y = g_espl.path_pt_def.end_pt.p.y +
                                               (MTLI_SinF32Rad(g_espl.path_pt_def.extend_pt.angle_rad)*g_espl.path_pt_def.extend_pt.p.x);
        }
        else
        {
            /* nothing to do */
        }
    }

    /* check lateral acceleration of new updated path */
    if (1U == g_espl.update_state)
    {
        abs_lat_acc = DetermineLatAcc(&g_espl.ess_path.arbitrated_reference_poly,p_input->host_state_gen->velocity_long_mps);

        if ((((f32)g_espl.mode_spec_cfg.max_lat_acc_dmps2*0.1F) + UPDATE_EXTRA_ACC_TOL_MARGIN) < abs_lat_acc)
        {
            retval = FALSE;
            UpdateBlockingId(retval,110U);
        }
    }

    /*determine extension path from points */
    DeterminePoly3rdOrder(p_ext_poly,&g_espl.path_pt_def.end_pt,&g_espl.path_pt_def.extend_pt);

    /* update end maneuver flags */
    if(3U == g_espl.update_state)
    {
        /* determine maneuver execution finished */
        dev_y = DetermineDataFromPoly(&g_espl.ess_path.arbitrated_reference_poly, 3,g_espl.ref_ctrl_pos,LC_POLY_OUT_YPOS);
        dev_ang = DetermineDataFromPoly(&g_espl.ess_path.arbitrated_reference_poly, 3,g_espl.ref_ctrl_pos,LC_POLY_OUT_ANG);
        if((MTLI_AbsF32(dev_y) < ((f32)g_espl.mode_spec_cfg.lat_offset_plan_traj_tol_cm * MTLI_CM_TO_M_F32)) &&
           (MTLI_AbsF32(dev_ang) < ((f32)g_espl.mode_spec_cfg.cap_angle_tol_10th_mrad*0.0001F)))
        {
            g_espl.maneuver_executed = TRUE;
        }

        /* Finish the steering operation */
        if(g_espl.path_pt_def.extend_pt.p.x < (p_input->host_state_gen->velocity_long_mps * CTRL_LAH_MARGIN_TIME))
        {
            retval = FALSE;
            UpdateBlockingId(retval,109U);
        }
    }

    g_espl.ess_path.valid = retval;
    g_espl.emergency_steering_active = retval;

#ifdef XESPL_DBG_ENABLE
    g_espl.dbg_data.max_lat_acc_10th_mps2 = (u8)(abs_lat_acc * 10.0F);
    g_espl.dbg_data.ego_motion_est = ego_motion_est;
#endif
}


/**
 * \brief Set controller active without deactivated position control
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void UpdateReturnCtrl(const struct ESPL_input_S *p_input)
{
    const struct CASP_boundary_S* p_align_lane = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_RBL];
    f32 default_path_length = 250.0F;
    f32 dev_ang;
    u32 delta_time;
    bool_T retval = TRUE;

    if(g_espl.coll_data.road_edge_act)
    {
        if (!g_espl.is_return_ctrl)
        {
            g_espl.coll_data.last_valid_timestamp_us = p_input->host_state_gen->timestamp_us;
            g_espl.maneuver_executed = FALSE;
            g_espl.is_return_ctrl = TRUE;
        }

        /* choose relevant lane boundary for reference path */
        if (g_espl.coll_data.is_avoid_dir_right)
        {
            p_align_lane = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_RBR];
        }

        /* set reference path */
        g_espl.ess_path.arbitrated_reference_poly.coeffs[0] = 0.0F;
        g_espl.ess_path.arbitrated_reference_poly.coeffs[1] = p_align_lane->polynomial.c;
        g_espl.ess_path.arbitrated_reference_poly.coeffs[2] = p_align_lane->polynomial.b;
        g_espl.ess_path.arbitrated_reference_poly.coeffs[3] = p_align_lane->polynomial.a;
        g_espl.ess_path.arbitrated_reference_poly.coeffs[4] = 0.0F;
        g_espl.ess_path.arbitrated_reference_poly.coeffs[5] = 0.0F;
        g_espl.ess_path.arbitrated_reference_poly.x_shift = 0.0F;
        g_espl.ess_path.arbitrated_reference_poly.x_start = 0.0F;
        g_espl.ess_path.arbitrated_reference_poly.x_end = default_path_length;

        g_espl.emergency_steering_active = retval;

        /* determine maneuver execution finished after a minimum time of return control was active */
        delta_time = p_input->host_state_gen->timestamp_us - g_espl.coll_data.last_valid_timestamp_us;
        if (delta_time > ((u32)MIN_TIME_RET_CTRL_ACT_MS*1000U))
        {
            dev_ang = DetermineDataFromPoly(&g_espl.ess_path.arbitrated_reference_poly, 3,g_espl.ref_ctrl_pos,LC_POLY_OUT_ANG);
            if(MTLI_AbsF32(dev_ang) < ((f32)g_espl.mode_spec_cfg.cap_angle_tol_10th_mrad*0.0001F))
            {
                g_espl.maneuver_executed = TRUE;
            }
        }


    }
    else
    {
        /* should be not reached -  only in no lane scenario the return control should be triggered */
        g_espl.emergency_steering_active = FALSE;
        retval = FALSE;
        UpdateBlockingId(retval,112U);
    }
}

/**
 * \brief Set controller active on AES Heading Alignment state
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void UpdateHeadingAlign(const struct ESPL_input_S *p_input)
{
    const struct CASP_boundary_S* p_align_lane;
    f32 default_path_length = 250.0F;
    f32 dev_ang;
    u8 road_edge_idx = (g_espl.coll_data.is_avoid_dir_right) ? CASP_BOUNDARY_IDX_RBR : CASP_BOUNDARY_IDX_RBL;
    u8 lane_idx      = (g_espl.coll_data.is_avoid_dir_right) ? CASP_BOUNDARY_IDX_R   : CASP_BOUNDARY_IDX_L;
    bool_T retval = TRUE;

    if (!g_espl.is_return_ctrl)
    {
        g_espl.coll_data.last_valid_timestamp_us = p_input->host_state_gen->timestamp_us;
        g_espl.maneuver_executed = FALSE;
        g_espl.heading_alignment_complete = FALSE;
        g_espl.is_return_ctrl = TRUE;
    }

    /* In no-lane scenario, align to road boundary; otherwise align to lane marking */
    if (   (CASP_ESM_AES_NO_LANE == p_input->emer_func_plan_input->operation_mode)
        && (0U != p_input->emer_func_plan_input->max_allow_lat_disp_no_lanes_cm))
    {
        p_align_lane = &p_input->road_model->boundaries[road_edge_idx];
    }
    else
    {
        p_align_lane = &p_input->road_model->boundaries[lane_idx];
    }
    
    /* set reference path */
    g_espl.ess_path.arbitrated_reference_poly.coeffs[0] = 0.0F;
    g_espl.ess_path.arbitrated_reference_poly.coeffs[1] = p_align_lane->polynomial.c;
    g_espl.ess_path.arbitrated_reference_poly.coeffs[2] = p_align_lane->polynomial.b;
    g_espl.ess_path.arbitrated_reference_poly.coeffs[3] = p_align_lane->polynomial.a;
    g_espl.ess_path.arbitrated_reference_poly.coeffs[4] = 0.0F;
    g_espl.ess_path.arbitrated_reference_poly.coeffs[5] = 0.0F;
    g_espl.ess_path.arbitrated_reference_poly.x_shift = 0.0F;
    g_espl.ess_path.arbitrated_reference_poly.x_start = 0.0F;
    g_espl.ess_path.arbitrated_reference_poly.x_end = default_path_length;
    
    g_espl.emergency_steering_active = retval;
    
    dev_ang = DetermineDataFromPoly(&g_espl.ess_path.arbitrated_reference_poly, 3, g_espl.ref_ctrl_pos, LC_POLY_OUT_ANG);
    
    /* evaluate heading alignment completion based on cap_angle_tol_10th_mrad relevant to target boundary */
    if (MTLI_AbsF32(dev_ang) < ((f32)g_espl.mode_spec_cfg.cap_angle_tol_10th_mrad * 0.0001F))
    {
        g_espl.heading_alignment_complete = TRUE;
    }
}

/**
 * \brief Set generic outputs
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void SetGenericOutputs(const struct ESPL_input_S *p_input,
                              const struct ESPL_output_S *p_output)
{
    p_output->ess_planning_state->update_count = g_espl.update_count;
    p_output->emergency_steering_profile->update_count = g_espl.update_count;
    p_output->emergency_steering_profile->ess_path.update_count = g_espl.update_count;
    p_output->ess_planning_state->timestamp_us = p_input->host_state_gen->timestamp_us;
    p_output->emergency_steering_profile->timestamp_us = p_input->host_state_gen->timestamp_us;
    p_output->emergency_steering_profile->ess_path.timestamp_us = p_input->host_state_gen->timestamp_us;

    p_output->emergency_steering_profile->valid = TRUE;
    p_output->ess_planning_state->valid = TRUE;
}

/**
 * \brief Calculates the output of the worker.
 *
 * If an error occurs the error code is set to CASP_EC_INPUT_INVALID, CASP_EC_CRITICAL or CASP_EC_OUTPUT_INVALID and the
 * status code may change to CASP_SC_ERROR indicating a reset is required.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 */
static void CalculateEsplOutput(const struct ESPL_input_S *p_input,
                                const struct ESPL_output_S *p_output)
{
    bool_T is_error = FALSE;

    if ((!p_input->collision_target_info->valid)
         || (!p_input->aeb_ess_input->valid)
         || (!p_input->aes_ess_free_path->valid)
         || (!p_input->emer_func_plan_input->valid)
         || (!p_input->emergency_function_status->valid)
         || (!p_input->host_state_gen->valid)
         || (!p_input->road_model->valid) )
    {
            is_error = TRUE;
            g_espl.error = CASP_EC_INPUT_INVALID;
    }


    if (!is_error)
    {
        if (   (CASP_ESI_READY_TO_ASSIST == p_input->emergency_function_status->ess_state_info)
            || (CASP_ESI_EVASION_ASSIST == p_input->emergency_function_status->ess_state_info))
        {
            /* init debug data for checking none activation root cause */
            g_espl.act_blocking_id = 0U;
#ifdef XESPL_DBG_ENABLE
            g_espl.dbg_data.act_blocking_id = 0U;
#endif

            if (!g_espl.emergency_steering_active)
            {
                PlanInitialPath(p_input);
            }
            else
            {
                UpdatePath(p_input);
            }
        }
        else if(CASP_ESI_RETURN_TO_PATH == p_input->emergency_function_status->ess_state_info)
        {
            g_espl.act_blocking_id = 0U;
#ifdef XESPL_DBG_ENABLE
            g_espl.dbg_data.act_blocking_id = 0U;
#endif
            UpdateReturnCtrl(p_input);
        }
        else if(CASP_ESI_HEADING_ALIGNMENT == p_input->emergency_function_status->ess_state_info)
        {
            UpdateHeadingAlign(p_input);
        }
        else
        {
            g_espl.emergency_steering_active = FALSE;
            g_espl.maneuver_executed = FALSE;
            g_espl.heading_alignment_complete = FALSE;
            g_espl.is_return_ctrl = FALSE;
            g_espl.act_blocking_id = 0U;
#ifdef XESPL_DBG_ENABLE
            g_espl.dbg_data.act_blocking_id = 0U;
#endif
        }

        g_espl.prev_timestamp_us = p_input->host_state_gen->timestamp_us;

        /* set outputs from maneuver calculations */
        p_output->ess_planning_state->ess_active = g_espl.emergency_steering_active;
        p_output->ess_planning_state->blocking_reason = MapBlockingIdToCaspReason(g_espl.act_blocking_id);
        p_output->emergency_steering_profile->ess_path = g_espl.ess_path;
        if (g_espl.is_return_ctrl)
        {
            p_output->ess_planning_state->maneuver_executed = FALSE;
            p_output->ess_planning_state->return_maneuver_executed = g_espl.maneuver_executed;
            p_output->ess_planning_state->heading_alignment_complete = g_espl.heading_alignment_complete;
            p_output->emergency_steering_profile->deactivate_pos_ctrl = TRUE;
        }
        else
        {
            p_output->ess_planning_state->maneuver_executed = g_espl.maneuver_executed;
            p_output->ess_planning_state->return_maneuver_executed = FALSE;
            p_output->ess_planning_state->heading_alignment_complete = FALSE;
            p_output->emergency_steering_profile->deactivate_pos_ctrl = FALSE;
        }
        p_output->ess_planning_state->maneuver_executed = g_espl.maneuver_executed;
        p_output->emergency_steering_profile->ess_active = g_espl.emergency_steering_active; /*outdated output value? */
    }

     SetGenericOutputs(p_input,p_output);

    /* error handling */
    if (is_error)
    {
        p_output->emergency_steering_profile->valid = FALSE;
        p_output->ess_planning_state->valid = FALSE;
        p_output->ess_planning_state->blocking_reason = CASP_EBR_NONE;
    }
}

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code CASP_EC_INPUT_NULL is set.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void ProcessEspl(const struct ESPL_input_S *p_input,
                        const struct ESPL_output_S *p_output)
{
    if (   (!g_espl.is_startup_complete)
        && ((NULL != p_input->host_state_gen) && (TRUE == p_input->host_state_gen->valid))
        && ((NULL == p_input->road_model) || (!p_input->road_model->valid))
        && ((NULL == p_input->collision_target_info) || (!p_input->collision_target_info->valid))
        && ((NULL == p_input->emer_func_plan_input) || (!p_input->emer_func_plan_input->valid))
        && ((NULL == p_input->aeb_ess_input) || (!p_input->aeb_ess_input->valid))
        && ((NULL == p_input->aes_ess_free_path) || (!p_input->aes_ess_free_path->valid))
       )
    {
        p_output->ess_planning_state->ess_active = FALSE;
        p_output->ess_planning_state->blocking_reason = CASP_EBR_NONE;
        p_output->emergency_steering_profile->ess_active = FALSE;

        /* set update count and timestamp for output */
        SetGenericOutputs(p_input,p_output);

        g_espl.error = CASP_EC_INPUT_INVALID;
    }
    /* check all non feedback inputs */
    else if(   (NULL != p_input->host_state_gen)
            && (NULL != p_input->road_model)
            && (NULL != p_input->collision_target_info)
            && (NULL != p_input->aeb_ess_input)
            && (NULL != p_input->aes_ess_free_path)
            && (NULL != p_input->emer_func_plan_input)
            && (NULL != p_input->emergency_function_status))
    {
        CalculateEsplOutput(p_input, p_output);

        g_espl.is_startup_complete = TRUE;
    }
    else
    {
        g_espl.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of ESPL_Update() */
        XESPL_ERRT(NULL != p_input->collision_target_info, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->aeb_ess_input, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->aes_ess_free_path, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->emer_func_plan_input, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->emergency_function_status, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XESPL_ERRT(NULL != p_input->road_model, ERRT_HIGH);
    }
}

/**
 * Calculates the end points of the emergency steering path for both directions.
 *
 * \param[out] p_goal_pt goal point of the emergency path for avoidance
 * \param[in] p_target_to_avoid Target that shall be avoided by the steering
 * \param[in] ang_to_ref_lane angle of the vehicle to reference lane at distance to collison zero
 * \param[in] is_head_on_trgt: flag to signal head on target
 * \param[in] is_aes_op_mode: is AES operation mode
 * \param[in] is_evasion_dir_right flag indicates the evasion direction
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 1560}
 * \req{30170_SWReqSpec_ADSP_Planning, 1561}
 * \req{30170_SWReqSpec_ADSP_Planning, 1172}
 * \req{30170_SWReqSpec_ADSP_Planning, 2058}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void GetGoalPtsFromTube(struct GL2D_point_f32_S *p_goal_pt,
                               const struct CASP_collision_target_S* const p_target_to_avoid,
                               f32 ang_to_ref_lane,
                               bool_T is_head_on_trgt,
                               bool_T is_evasion_dir_right)
{
    f32 steer_dist_from_mid;
    f32 vel, lat_vel, long_vel, time_to_coll, dyn_overlap_increase;
    f32 overlap_y_part;
    f32 lat_vel_margin_fac = 1.0F;
    f32 long_vel_margin_fac = 1.0F;
    si32 steer_dist_from_mid_cm;
    si16 dist_to_coll_margin_cm = 0;
    u16 distance_to_bumper_cm;
    si16 goal_dist_cm;
    
    /* initial calculations */
    vel = ((f32)p_target_to_avoid->abs_speed_cmps * MTLI_CM_TO_M_F32) * lat_vel_margin_fac;
    time_to_coll = (f32)p_target_to_avoid->time_to_collision_ms * MTLI_MSEC_TO_SEC_F32;

    /* set collision target specific lateral margins */
    if ((CASP_C_PEDESTRIAN == p_target_to_avoid->classification) || (CASP_C_BICYCLE == p_target_to_avoid->classification))
    {
        steer_dist_from_mid_cm = (si32)g_espl.config.lat_safety_dist_vru_cm;
        lat_vel_margin_fac = (f32)g_espl.config.lat_safety_dist_vru_spd_fac_100th *0.01F;
    }
    else if (CASP_C_MOTORBIKE == p_target_to_avoid->classification)
    {
        steer_dist_from_mid_cm = (si32)g_espl.config.lat_safety_dist_motorbike_cm;
        lat_vel_margin_fac = 1.0F;
    }
    else
    {
        steer_dist_from_mid_cm = (si32)g_espl.config.lat_safety_dist_cm;
        lat_vel_margin_fac = 1.0F;
    }
    
    /* set longitudinal margins in head on scenarios */
    if(is_head_on_trgt)
    {
        long_vel_margin_fac = (f32)g_espl.mode_spec_cfg.head_on_trgt_spd_fac_100th * 0.01F;
        long_vel = vel * long_vel_margin_fac;
        dist_to_coll_margin_cm = MTLI_MinSi16(0, (si16)(long_vel * time_to_coll * 100.0F));
    }

    /* determine y part for goal position from overlap distances consider lateral movement of collision target */
    lat_vel = vel * lat_vel_margin_fac;
    dyn_overlap_increase = (lat_vel * MTLI_SinF32Rad((f32)p_target_to_avoid->box.orientation_mrad*MTLI_MRAD_TO_RAD_F32)) * time_to_coll;
    if (is_evasion_dir_right)
    {
        overlap_y_part = -(f32)p_target_to_avoid->overlap_right_cm*MTLI_CM_TO_M_F32;
        overlap_y_part += MTLI_MinF32(dyn_overlap_increase,0.0F);
    }
    else
    {
        overlap_y_part = (f32)p_target_to_avoid->overlap_left_cm*MTLI_CM_TO_M_F32;
        overlap_y_part += MTLI_MaxF32(dyn_overlap_increase,0.0F);
    }

    /* determine x position of goal position */
    distance_to_bumper_cm = g_espl.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm
                            + g_espl.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm;
    goal_dist_cm = (si16)distance_to_bumper_cm;
    goal_dist_cm += (0U == g_espl.config.is_test_mode) ? (p_target_to_avoid->distance_to_collision_cm + dist_to_coll_margin_cm) : (si16)g_espl.config.test_dtc_cm;
    p_goal_pt->x = (f32)goal_dist_cm*MTLI_CM_TO_M_F32;


    /* Calculate the distance between the target outer side and the goal point */
    steer_dist_from_mid_cm += ((si32)g_espl.p_variant_config->veh_dimensions.vehicle_width_cm / 2);

    /*angle correction of lateral distance*/
    steer_dist_from_mid = ((f32)steer_dist_from_mid_cm*MTLI_CM_TO_M_F32)*MTLI_CosF32Rad(ang_to_ref_lane);
    steer_dist_from_mid = (is_evasion_dir_right) ? -steer_dist_from_mid : steer_dist_from_mid;

    if (0U == g_espl.config.is_test_mode)
    {
        p_goal_pt->y = overlap_y_part + steer_dist_from_mid;
    }
    else
    {
        p_goal_pt->y = (is_evasion_dir_right) ? (-(f32)g_espl.config.test_lateral_overlap_cm*MTLI_CM_TO_M_F32) : ((f32)g_espl.config.test_lateral_overlap_cm*MTLI_CM_TO_M_F32);
    }
}

/**
 * determine lane based Y margin
 *
 * \param[in] p_goal_pt goal point of the ess path
 * \param[in] p_lane boundary lane
 * \param[in] safety_margin_cm safety margin between lane and goal position
 * \param[in] is_right_side flag which decide between right and left lane side
 * \ return: y extra margin based from avoidance point to lane border limit
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 2053}
 * \req{30170_SWReqSpec_ADSP_Planning, 2054}
 * \req{30170_SWReqSpec_ADSP_Planning, 2055}
 * \req{30170_SWReqSpec_ADSP_Planning, 1563}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetLaneBasedYMargin(const struct GL2D_point_f32_S* const p_goal_pt,
                               const struct MTLI_cubic_polynomial_f32_S* const p_lane,
                               si16 safety_margin_cm, bool_T is_right_side)
{
    f32 lane_to_target_y;
    f32 min_dist_to_line;
    f32 y_extra_margin = -1.0F;

    min_dist_to_line = (((f32)g_espl.p_variant_config->veh_dimensions.vehicle_width_cm * 0.5F) + (f32)safety_margin_cm)
                       * MTLI_CM_TO_M_F32;

    if(MTLI_EvalPoly3rdDegF32(&lane_to_target_y, p_lane, p_goal_pt->x))
    {
        if (is_right_side)
        {
            y_extra_margin = p_goal_pt->y - (lane_to_target_y+min_dist_to_line);
        }
        else
        {
            y_extra_margin = (lane_to_target_y-min_dist_to_line) - p_goal_pt->y;
        }
    }

    return  y_extra_margin;
}

/**
 * \brief Compute data for given x-position from given polynomial
 *
 * \param[in] p_poly: 3rd,4th,5th order polynomial
 * \param[in] poly_order: order of the polynomial -possible: 3,4,5
 * \param[in] xi: given x-position
 * \param[in] poly_out_id: define the output return data
 * \return data related to inputs
 */
static f32 DetermineDataFromPoly(const struct CASP_lat_plan_quintic_poly_S* p_poly,u8 poly_order,
                                 f32 xi, enum espl_lc_poly_out_data_id_E poly_out_id)
{
    f32 fy1,fy2, fyt;
        f32 ret_val;
        f32 x_sum = 1.0F;
        f32 xi1 = xi - p_poly->x_shift;
        u8 i;

        switch(poly_out_id)
        {
        case LC_POLY_OUT_YPOS:
            /* determine y with a5*x^5+...a1*x+a0 */
            ret_val = p_poly->coeffs[0];
            for(i=1U; i<=poly_order; ++i)
            {
                x_sum *= xi1;
                ret_val += (p_poly->coeffs[i] * x_sum);
            }
            break;

        case LC_POLY_OUT_ANG:
            /* determine 1st derivative y'=5*a5*x^4+...+a1 */
            fy1 = p_poly->coeffs[1];
            for(i=2U; i<=poly_order; ++i)
            {
                x_sum *= xi1;
                fy1 += ((f32)i * p_poly->coeffs[i] * x_sum);
            }
            /* determine angle from 1st derivative */
            ret_val = MTLI_AtanF32Rad(fy1);
            break;

        case LC_POLY_OUT_CURV:
            /* determine 1st and 2nd derivative y'=5*a5*x^4+...+a1, y''=5*4*a5*x^3+...+2*a2 */
            fy1 = p_poly->coeffs[1];
            fy2 = 0.0F;
            for(i=2U; i<=poly_order; ++i)
            {
                fy2 += (((f32)i-1.0F)*(f32)i * p_poly->coeffs[i] * x_sum);
                x_sum *= xi1;
                fy1 += ((f32)i * p_poly->coeffs[i] * x_sum);
            }
            /* determine curvature as following: curvature =  fy2./(1+fy1.^2).^(3/2) */
            (void)MTLI_SqrtF32(&fyt,1.0F+(fy1*fy1));
            ret_val = fy2/(fyt*fyt*fyt);
            break;

        default:
            /*do nothing*/
            break;
        }

    return ret_val;
}

/**
 * \brief Compute 3rd order polynomial determined by start and end point
 *
 * \param[out] p_poly_out: data of 3rd oder polynomial
 * \param[in] p_pt0 start point
 * \param[in] p_pt1 end point
 */
static void  DeterminePoly3rdOrder(struct CASP_lat_plan_quintic_poly_S* p_poly_out,
                                   const struct GL2D_frame_f32_S* p_pt0,
                                   const struct GL2D_frame_f32_S* p_pt1)
{
    f32 dx = p_pt1->p.x - p_pt0->p.x;
    f32 dy = p_pt1->p.y - p_pt0->p.y;
    /* determine 1st derivative from angle for two points*/
    f32 m0 = MTLI_TanF32Rad(p_pt0->angle_rad);
    f32 m1 = MTLI_TanF32Rad(p_pt1->angle_rad);
    f32 dx2, dx3;


    /*determine x^2 ,x^3 ,x^4 */
    dx2 = dx*dx;
    dx3 = dx2*dx;

    /*determine coefficient from given y1,y1',y2,y2' */
    p_poly_out->coeffs[0] = p_pt0->p.y;
    p_poly_out->coeffs[1] = m0;
    p_poly_out->coeffs[2] = (3.0F*dy)/dx2;
    p_poly_out->coeffs[2] -= (m1+(2.0F*m0))/dx;
    p_poly_out->coeffs[3] = (m1+m0)/dx2;
    p_poly_out->coeffs[3] -= (2.0F*dy)/dx3;
    p_poly_out->coeffs[4] = 0.0F;
    p_poly_out->coeffs[5] = 0.0F;

    p_poly_out->x_shift = p_pt0->p.x;

    /* valid range of the polynomial is limited by the two given points */
    p_poly_out->x_start = p_pt0->p.x;
    p_poly_out->x_end = p_pt1->p.x;

}

/**
 * Determines the maximum lateral acceleration on a polynomial in a certain range.
 *
 * \param[in] quintic polynomial
 * \param[in] vel_mps Ego velocity
 * \return at_acc lateral acceleration in meter per square seconds
 *
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 209}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetermineLatAcc(const struct CASP_lat_plan_quintic_poly_S* const p_poly_path,f32 vel_mps)
{
    /* check only last and first point because evasion path is only 3rd order(coeff4,5=0) */
    f32 curv0 = DetermineDataFromPoly(p_poly_path, 3,p_poly_path->x_start,LC_POLY_OUT_CURV);
    f32 curv1 = DetermineDataFromPoly(p_poly_path, 3,p_poly_path->x_end,LC_POLY_OUT_CURV);
    f32 max_abs_curv = MTLI_MaxF32(MTLI_AbsF32(curv0),MTLI_AbsF32(curv1));

    return (vel_mps * vel_mps) * max_abs_curv;
}


/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 335}
 * \req{30170_SWReqSpec_ADSP_Planning, 475}
 * \req{30170_SWReqSpec_ADSP_Planning, 476}
 * \req{30170_SWReqSpec_ADSP_Planning, 477}
 * \req{30170_SWReqSpec_ADSP_Planning, 478}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ESPL_Init(void)
{
    /* Reset that worker configurations were set. */
    g_espl.config_is_set = FALSE;
    g_espl.var_config_is_set = FALSE;

    g_espl.status = CASP_SC_ERROR;
    g_espl.error = CASP_EC_SETUP_INCOMPLETE;
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 336}
 * \req{30170_SWReqSpec_ADSP_Planning, 482}
 * \req{30170_SWReqSpec_ADSP_Planning, 483}
 * \req{30170_SWReqSpec_ADSP_Planning, 484}
 * \req{30170_SWReqSpec_ADSP_Planning, 487}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T ESPL_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_espl.p_variant_config = p_config;
        g_espl.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XESPL_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 338}
 * \req{30170_SWReqSpec_ADSP_Planning, 486}
 * \req{30170_SWReqSpec_ADSP_Planning, 488}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ESPL_GetConfig(struct ESPL_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (g_espl.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_espl.config;
        }
        else
        {
            /* Return default config */
            GetDefaultEsplConfig(p_config);
        }
    }
    else
    {
        XESPL_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 339}
 * \req{30170_SWReqSpec_ADSP_Planning, 489}
 * \req{30170_SWReqSpec_ADSP_Planning, 490}
 * \req{30170_SWReqSpec_ADSP_Planning, 491}
 * \req{30170_SWReqSpec_ADSP_Planning, 492}
 * \req{30170_SWReqSpec_ADSP_Planning, 493}
 * \req{30170_SWReqSpec_ADSP_Planning, 781}
 * \req{30170_SWReqSpec_ADSP_Planning, 782}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T ESPL_SetConfig(const struct ESPL_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if((NULL != p_config) && g_espl.var_config_is_set)
    {
        g_espl.config = *p_config;
        g_espl.config_is_set = TRUE;
        config_valid = TRUE;
    }
    else
    {
        XESPL_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 343}
 * \req{30170_SWReqSpec_ADSP_Planning, 344}
 * \req{30170_SWReqSpec_ADSP_Planning, 479}
 * \req{30170_SWReqSpec_ADSP_Planning, 480}
 * \req{30170_SWReqSpec_ADSP_Planning, 481}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ESPL_Reset(void)
{
    if(   (g_espl.var_config_is_set)
       && (g_espl.config_is_set))
    {
        g_espl.update_count = 0U;

        g_espl.emergency_steering_active = FALSE;
        g_espl.maneuver_executed = FALSE;
        g_espl.heading_alignment_complete = FALSE;
        g_espl.is_return_ctrl = FALSE;
        g_espl.act_blocking_id = 0U;
        (void)memset(&g_espl.path_pt_def, 0, sizeof(g_espl.path_pt_def));
        (void)memset(&g_espl.lane_cross_data, 0, sizeof(g_espl.lane_cross_data));
#ifdef XESPL_DBG_ENABLE
        (void)memset(&g_espl.dbg_data, 0, sizeof(g_espl.dbg_data));
#endif
        g_espl.prev_timestamp_us = 0U;

        g_espl.status = CASP_SC_STANDBY;
        g_espl.error = CASP_EC_NONE;

        /* Position of the front bumper which is the reference control point in meters (used for all calculations) */
        g_espl.ref_ctrl_pos =
                ((f32)g_espl.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm +
                 (f32)g_espl.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm) * MTLI_CM_TO_M_F32;

        g_espl.is_startup_complete = FALSE;

    }
    else
    {
        g_espl.status = CASP_SC_ERROR;
        g_espl.error = CASP_EC_CONFIG_INVALID;
    }
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 347}
 * \req{30170_SWReqSpec_ADSP_Planning, 349}
 * \req{30170_SWReqSpec_ADSP_Planning, 350}
 * \req{30170_SWReqSpec_ADSP_Planning, 351}
 * \req{30170_SWReqSpec_ADSP_Planning, 352}
 * \req{30170_SWReqSpec_ADSP_Planning, 506}
 * \req{30170_SWReqSpec_ADSP_Planning, 507}
 * \req{30170_SWReqSpec_ADSP_Planning, 508}
 * \req{30170_SWReqSpec_ADSP_Planning, 509}
 * \req{30170_SWReqSpec_ADSP_Planning, 510}
 * \req{30170_SWReqSpec_ADSP_Planning, 511}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ESPL_Update(const struct ESPL_input_S input,
                 struct ESPL_output_S output)
{
    /* invalidate all output */
    SetEsplOutputInvalid(&output);

    if(CASP_SC_STANDBY == g_espl.status)
    {
        /* check all outputs */
        if(   (NULL != output.emergency_steering_profile)
           && (NULL != output.ess_planning_state))
        {
            g_espl.status = CASP_SC_UPDATING;

            ProcessEspl(&input, &output);
            ++g_espl.update_count;

            if (CASP_SC_ERROR != g_espl.status)
            {
                g_espl.status = CASP_SC_STANDBY;
            }
        }
        else
        {
            g_espl.error = CASP_EC_OUTPUT_NULL;
            g_espl.status = CASP_SC_ERROR;

            XESPL_ERRT(NULL != output.emergency_steering_profile, ERRT_HIGH);
            XESPL_ERRT(NULL != output.ess_planning_state, ERRT_HIGH);
        }
    }
    else if (CASP_SC_ERROR != g_espl.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_espl.error = CASP_EC_NOT_IN_STANDBY;
        g_espl.status = CASP_SC_ERROR;
    }
    else
    {
        /* keep old error code */
    }
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 345}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_status_code_E ESPL_GetState(void)
{
    return g_espl.status;
}

/**
 * \requirements
 * \req{30170_SWReqSpec_ADSP_Planning, 326}
 * \req{30170_SWReqSpec_ADSP_Planning, 346}
 * \req{30170_SWReqSpec_ADSP_Planning, 502}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_error_code_E ESPL_GetError(void)
{
    enum CASP_error_code_E ret_val = g_espl.error;

    if(CASP_SC_ERROR != g_espl.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_espl.error = CASP_EC_NONE;
    }
    return ret_val;
}


#ifdef XESPL_DBG_ENABLE
/**
 * \requirements TODO
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ESPL_GetDebugData(struct ESPL_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_espl.dbg_data;
    }
    else
    {
        XESPL_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif

/**
 * end of doxygen command ingroup
 * \}
 */
