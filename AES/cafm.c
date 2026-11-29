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

/** \file cafm.c
 *
 * \ingroup cafm
 * \brief   CAFM configurations.
 *
 */
 
/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dassert.h"                             /* Standard definitions      */
#include "dstdbool.h"                            /* Standard definitions      */
#include "dstdint.h"                             /* Standard definitions      */
#include "dstring.h"                             /* Standard definitions      */
#include "tmp_pdf.h"                             /* Project definitions       */

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "cafm.h"
#include "cafm_input_callbacks.h"
#include "cafm_zpy.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "gl2d.h"
#include "gl2dfloat.h"
#include "cafc_loc.h"

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
#include "colt.h"
#ifdef XCAFM_DBG_ENABLE
#include "colt_dbg.h"
#endif /* XCAFM_DBG_ENABLE */
#include "ebpl.h"
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
#include "dgaf.h"
#endif
#endif

#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON))
#include "cafc_loc.h"
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
#include "lcam.h"
#include "lcam_loc.h"
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
#include "dowm.h"
#include "dowm_loc.h"
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
#include "rcwm.h"
#endif

#ifndef F_DAS_CAFS_MOIS_1
#define F_DAS_CAFS_MOIS_1 F_DAS_OFF
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
#include "mois.h"
#endif
#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
#include "bsis.h"
#include "mtlisiconv.h"
#endif

#include "serl_caf_cafc.h"

#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
#include "rutm.h"
#endif

#ifdef XCAFM_DBG_PRINT_ENABLE
#include "stdio.h"
#endif

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*                  Declarations of local function like macros                */
/******************************************************************************/

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
static struct CAFC_rear_ego_path_S cafm_ego_path;

struct cam_cfg_S
{
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    struct COLT_cfg_S colt_cfg;
    struct EBPL_cfg_S ebpl_cfg;
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    struct DOWM_cfg_S dow_cfg;
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    struct idtLcasData lca_cfg;
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
struct RCWM_cfg_S rcwm_cfg;
#endif
#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    struct MOIS_mod_cfg_S mois_cfg;
#endif
#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    struct BSIS_cfg_S bsis_cfg;
#endif
};

struct CAFC_module_name_S
{
    u8 name[8];
};

struct CAFC_module_state_S
{
    struct CAFC_module_name_S module;
    enum CAPP_state_E state;
    enum CAPP_error_code_E error;
};

struct cam_module_state_fp_S
{
    struct CAFC_module_name_S module;
    enum CAPP_state_E (*moduleStateFn)(void);
    enum CAPP_error_code_E (*moduleErrorFn)(void);
};

static enum CAPP_state_E LocGetState(void);

/**
 * Module names and callback functions for status and errors
 */
static const struct cam_module_state_fp_S module_state_fp[] =
{
     {{{(u8)'C',(u8)'A',(u8)'F',(u8)'M',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &LocGetState, &CAFM_GetError}
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    ,{{{(u8)'C',(u8)'O',(u8)'L',(u8)'T',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &COLT_GetState, &COLT_GetError}
    ,{{{(u8)'E',(u8)'B',(u8)'P',(u8)'L',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &EBPL_GetState, &EBPL_GetError}
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    ,{{{(u8)'L',(u8)'C',(u8)'A',(u8)'S',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &LCAM_GetState, &LCAM_GetError}
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    ,{{{(u8)'D',(u8)'O',(u8)'W',(u8)'S',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &DOWM_GetState, &DOWM_GetError}
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    ,{{{(u8)'R',(u8)'C',(u8)'W',(u8)'A',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &RCWM_GetState, &RCWM_GetError}
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    ,{{{(u8)'M',(u8)'O',(u8)'I',(u8)'S',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &MOIS_GetState, &MOIS_GetError}
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    ,{{{(u8)'B',(u8)'S',(u8)'I',(u8)'S',(u8)'\0',(u8)'\0',(u8)'\0',(u8)'\0'}}, &BSIS_GetState, &BSIS_GetError}
#endif
};

#define LOC_CAFM_STATE_ARRAY_ID 0 /* Index of CAFM */
#define CAFM_MODULE_COUNT (sizeof(module_state_fp)/sizeof(module_state_fp[0]))

struct cam_S
{
    struct CAFC_module_state_S module_states[CAFM_MODULE_COUNT];

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    struct CAFC_brake_control_S brake_control;
    struct CAFC_collision_target_list_S collision_target_list;
    struct CAFC_collision_target_list_S side_collision_target_list;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    struct CAFC_collision_target_list_S collision_target_list_cv;
#endif
    struct CAFC_collision_target_info_S collision_target_info;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    struct CAFC_collision_target_info_S collision_target_info_cv;
#endif
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    struct CAFC_brake_control_S brake_control_dgaf;
#endif
# ifdef XCAFM_DBG_ENABLE
    bool_T brake_control_from_cv;
# endif /* XCAFM_DBG_ENABLE */
#endif

    enum DAPM_state_E cafm_state;
    enum CAPP_error_code_E cafm_error;
};

struct cam_input_S
{
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    struct COLT_input_S colt_input;
    struct EBPL_input_S ebpl_input;
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    struct DGAF_input_S dgaf_input;
#endif
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    struct LCAM_input_S lcam_input;
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    struct DOWM_input_S dowm_input;
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    struct MOIS_input_S mois_input;
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    struct BSIS_input_S bsis_input;
#endif
};

struct cam_output_S
{
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    struct COLT_output_S colt_output;
    struct EBPL_output_S ebpl_output;
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    struct DGAF_output_S dgaf_output;
#endif
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    struct MOIS_output_S mois_output;
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    struct BSIS_output_S bsis_output;
#endif
    u8 dummy;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
static struct cam_S cam;
/**
 * Indicates whether the cafm module configuration is already set.
 */
static bool_T cafm_cfg_set;

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#ifdef XCAFM_DBG_PRINT_ENABLE
static void PrintDbgInfo(const struct CAFM_input_S* p_input);
#endif

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
static void UpdateTurtlePointsCafm(struct GL2D_point32_S turtlePoints_mm[],
                               const uint_fast8_t turtle_n_points,
                               const f32 turtle_points_min_dist_mm_sq,
                               const struct ODOC_output_S* const odoc_output)
{
    f32 delta_dist_mm_sq = ((((f32)turtlePoints_mm[0].x - (f32)odoc_output->veh_pos_si32.frame.p.x) * ((f32)turtlePoints_mm[0].x - (f32)odoc_output->veh_pos_si32.frame.p.x))
                           + (((f32)turtlePoints_mm[0].y - (f32)odoc_output->veh_pos_si32.frame.p.y) * ((f32)turtlePoints_mm[0].y - (f32)odoc_output->veh_pos_si32.frame.p.y)));

    if(delta_dist_mm_sq >= turtle_points_min_dist_mm_sq)
    {
        for (uint_fast8_t ii = turtle_n_points - 1U; ii > 0U; ii--)
        {
            turtlePoints_mm[ii].x = turtlePoints_mm[ii-1U].x;
            turtlePoints_mm[ii].y = turtlePoints_mm[ii-1U].y;
        }
        turtlePoints_mm[0].x = odoc_output->veh_pos_si32.frame.p.x;
        turtlePoints_mm[0].y = odoc_output->veh_pos_si32.frame.p.y;
    }
}

static void UpdateModuleStates(const bool_T update, struct CAFC_module_state_S module_states[])
{
    bool_T is_one_module_in_error = FALSE;
    bool_T is_one_module_not_update_standby = FALSE;

    /* Start with index 1. Index 0 is the overall status of the OBJM module */
    for (u8 i=1U; i < CAFM_MODULE_COUNT; i++)
    {
        const struct cam_module_state_fp_S* const entry = &module_state_fp[i];

        const enum CAPP_state_E      tmp_state = entry->moduleStateFn();
        const enum CAPP_error_code_E tmp_error = entry->moduleErrorFn();

        if (tmp_error != CAPP_ERR_NONE)
        {
            is_one_module_in_error = TRUE;
        }

        if ((tmp_state == CAPP_STATE_STANDBY) || (tmp_state == CAPP_STATE_UPDATING))
        {
            /* All is well. Nothing to worry */
        }
        else
        {
            is_one_module_not_update_standby = TRUE;
        }

        module_states[i].module = entry->module;
        module_states[i].state = tmp_state;
        module_states[i].error = tmp_error;
    }

    if (is_one_module_in_error || is_one_module_not_update_standby)
    {
        cam.cafm_error = CAPP_ERR_CFG_FAILED;
        cam.cafm_state = DAPM_STATE_ERROR;
    }
    else
    {
        cam.cafm_error = CAPP_ERR_NONE;
        cam.cafm_state = update ? DAPM_STATE_UPDATING : DAPM_STATE_STANDBY;
    }

    const struct cam_module_state_fp_S* const cafm_entry = &module_state_fp[LOC_CAFM_STATE_ARRAY_ID];
    module_states[LOC_CAFM_STATE_ARRAY_ID].module = cafm_entry->module;
    module_states[LOC_CAFM_STATE_ARRAY_ID].state  = cafm_entry->moduleStateFn();
    module_states[LOC_CAFM_STATE_ARRAY_ID].error  = cafm_entry->moduleErrorFn();
}

#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON))
static void FillObjectList(
    struct idtRadarObject* const radar_obj_list,
    const f32 veh_speed_cm_s,
    const f32 veh_yaw_rate_rad_s,
    const u32 timestamp_2us)
{
    u8 track_ids[OBJC_MAX_NUM_EXT_DYN_OBJS];
    u8 num_tracks = OBJC_MAX_NUM_EXT_DYN_OBJS;
    u8 obj_idx;
    u8 prev_bsd_id = LCAM_GetPrevAlertId();

    struct idtObjectHeader* const rad_obj_header = &radar_obj_list->header;

    rad_obj_header->TimeStamp = timestamp_2us * 2u;
    rad_obj_header->CycleNumber = 0;
    rad_obj_header->NumObject = 0;

    /* Get extended dynamic objects */
    OBJC_GetAllExtDynMapObjIds(&track_ids[0], &num_tracks);

    for (obj_idx = 0; obj_idx < num_tracks; obj_idx++)
    {
        struct OBJC_ext_dyn_object_S input_track;
        bool_T rslt = OBJC_GetExtendedDynamicObj(&input_track, track_ids[obj_idx]);

        if ((TRUE == rslt) && (rad_obj_header->NumObject < RFCI_LOC_MAX_NUM_OBJS))
        {
            if ((input_track.age > 10U) && (input_track.dead_probability < 0.1f) && (input_track.is_stopped == FALSE)
                    && (fabsf(input_track.x_mm) < 300000.0f) && (fabsf(input_track.y_mm) < 300000.0f) /* This is done to avoid overflow of si16 which is used to save x and y position.*/
                    && ((fabsf(input_track.driven_dist) > 2.0f) || (input_track.age < 15U) || (veh_speed_cm_s > 700.0f) || (veh_speed_cm_s < 278.0f) || (input_track.track_id == prev_bsd_id)))
            {
                const f32 speed_cm_s = input_track.speed_mm_s / 10.0f;
                const f32 ang_rad = MTLI_ConvDegToRad(input_track.theta_deg);
                const f32 abs_vx_cm_s = speed_cm_s * cosf(ang_rad);
                const f32 abs_vy_cm_s = speed_cm_s * sinf(ang_rad);

                struct idtObjectE* const p_obj = &radar_obj_list->item[rad_obj_header->NumObject];

                /* Check if the position is ok, or a reference point needs to be computed!!! */
                p_obj->X = MTLI_ConvRoundF32ToSi16(input_track.x_mm / 10.0f);
                p_obj->Y = MTLI_ConvRoundF32ToSi16(input_track.y_mm / 10.0f);
                p_obj->ID = input_track.track_id;
                /* Check if it is relative velocity what is needed!!! */
                p_obj->Vx = MTLI_ConvRoundF32ToSi16((abs_vx_cm_s - veh_speed_cm_s) + ((f32)p_obj->Y * veh_yaw_rate_rad_s));
                p_obj->Vy = MTLI_ConvRoundF32ToSi16(abs_vy_cm_s - ((f32)p_obj->X * veh_yaw_rate_rad_s));
                p_obj->Abs_vx = MTLI_ConvRoundF32ToSi16(abs_vx_cm_s);
                p_obj->Abs_vy = MTLI_ConvRoundF32ToSi16(abs_vy_cm_s);
                p_obj->Vabs = MTLI_ConvRoundF32ToSi16(speed_cm_s);
                p_obj->Length = MTLI_ConvRoundF32ToU16(input_track.length_mm / 10.0f);
                p_obj->Width = MTLI_ConvRoundF32ToU16(input_track.width_mm / 10.0f);
                p_obj->TrackAge = input_track.age;
                p_obj->ExistenceProbability = MTLI_ConvRoundF32ToU8((1.0f - input_track.dead_probability) * (f32)U8_MAX);
                p_obj->Orientation = (MTLI_GetRadInRange(ang_rad) < 0.0f) ? MTLI_ConvCeilF32ToSi16(MTLI_GetRadInRange(ang_rad) * 1000.0f) : MTLI_ConvFloorF32ToSi16(MTLI_GetRadInRange(ang_rad) * 1000.0f);

                p_obj->ReferencePoint = 9; /* REF_PT_CENTER -> If this changes it needs to be reflected here!!! */
                p_obj->OrientationQuality = MTLI_ConvRoundF32ToU8(sqrtf(input_track.var_ang_rad2)); /* Check if this works, otherwise, hardcode to something <= RCTA_ORIQ_THR */
                p_obj->ObjectType = (u8) input_track.classification;

                rad_obj_header->NumObject++;
            }
        }
        else
        {
            /* Something went wrong, ID not found or no space to add target*/
            XCAFM_ERRT(FALSE, ERRT_INFO);
        }
    }
}
#endif /* ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON)) */

static enum CAPP_state_E LocGetState(void)
{
    enum CAPP_state_E state;
    switch (cam.cafm_state)
    {
    case DAPM_STATE_ERROR:
        state = CAPP_STATE_ERROR;
        break;
    case DAPM_STATE_OFF:
    case DAPM_STATE_STANDBY:
    case DAPM_STATE_SHUTDOWN:
        state = CAPP_STATE_STANDBY;
        break;
    case DAPM_STATE_UPDATING:
        state = CAPP_STATE_UPDATING;
        break;
    default:
        state = CAPP_STATE_ERROR;
        break;
    }

    return state;
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/* Reset modules (clear everything including config) */
void CAFM_Reset(void)
{
    (void)memset(&cam, 0, sizeof(struct cam_S));
    cafm_cfg_set = FALSE;

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    COLT_Reset();
    EBPL_Reset();
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    DGAF_Reset();
#endif
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    LCAM_Reset();
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    DOWM_Reset();
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    RCWM_Reset();
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    MOIS_Reset();
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    BSIS_Reset();
#endif
}

void CAFM_GetCfg(
    struct CAFM_cfg_S* const p_module_cfg)
{
    if (NULL != p_module_cfg)
    {
        if(cafm_cfg_set != TRUE)
        {
            (void)memset(p_module_cfg, 0, sizeof(*p_module_cfg));
        }
        else
        {
            /* Do nothing, module config already set, we can read it */
        }
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        COLT_GetConfig(&p_module_cfg->colt_cfg);
        EBPL_GetConfig(&p_module_cfg->ebpl_cfg);
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
        DGAF_GetConfig(&p_module_cfg->dgaf_cfg);
#endif
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
        LCAM_GetConfig(&p_module_cfg->lcas_cfg);
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
        DOWM_GetConfig(&p_module_cfg->dows_cfg);
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
        RCWM_GetConfig(&p_module_cfg->rcwm_cfg);
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
        MOIS_GetConfig(&p_module_cfg->mois_cfg);
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        BSIS_GetConfig(&p_module_cfg->bsis_cfg);
#endif
    }
    else
    {
        /* COVERAGE */
        /*<<ASSERT: Null pointer>>*/
        XCAFM_ERRT(FALSE, ERRT_HIGH);
    }

}

void CAFM_SetVehCfg(
    const struct CAPP_vehicle_geometry_S* const p_vehicle_cfg)
{
    if (NULL != p_vehicle_cfg)
    {
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        COLT_SetVehicleCfg(p_vehicle_cfg);
        EBPL_SetVehicleCfg(p_vehicle_cfg);
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
        DGAF_SetVehicleCfg(p_vehicle_cfg);
#endif
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
        LCAM_SetVehicleCfg(p_vehicle_cfg);
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
        DOWM_SetVehicleCfg(p_vehicle_cfg);
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
        RCWM_SetVehicleCfg(p_vehicle_cfg);
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
        MOIS_SetVehicleCfg(p_vehicle_cfg);
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        BSIS_SetVehicleConfig(p_vehicle_cfg);
#endif
    }
    else
    {
        cam.cafm_state = DAPM_STATE_ERROR;
        cam.cafm_error = CAPP_ERR_CFG_FAILED;

        /* COVERAGE */
        /*<<ASSERT: Null pointer>>*/
        XCAFM_ERRT(FALSE, ERRT_HIGH);
    }
}

void CAFM_SetCfg(
    const struct CAFM_cfg_S* const p_module_cfg)
{
    if (NULL != p_module_cfg)
    {
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        COLT_SetConfig(&p_module_cfg->colt_cfg);
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        COLT_DisableVaeb();
#endif
        EBPL_SetConfig(&p_module_cfg->ebpl_cfg);
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
        DGAF_SetConfig(&p_module_cfg->dgaf_cfg);
#endif
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
        LCAM_SetConfig(&p_module_cfg->lcas_cfg);
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
        DOWM_SetConfig(&p_module_cfg->dows_cfg);
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
        (void)RCWM_SetConfig(&p_module_cfg->rcwm_cfg);
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
        // TODO:
        (void)MOIS_SetConfig(&p_module_cfg->mois_cfg);
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        BSIS_SetConfig(&p_module_cfg->bsis_cfg);
#endif
        cafm_cfg_set = TRUE;
        cam.cafm_state = DAPM_STATE_ERROR;
        cam.cafm_error = CAPP_ERR_CFG_INCOMPLETE;
    }
    else
    {
        cafm_cfg_set = FALSE;
        cam.cafm_state = DAPM_STATE_ERROR;
        cam.cafm_error = CAPP_ERR_CFG_FAILED;

        /* COVERAGE */
        /*<<ASSERT: Null pointer>>*/
        XCAFM_ERRT(FALSE, ERRT_HIGH);
    }
}

/* Initialize modules (after config is set) */
void CAFM_Init(void)
{
    u8 index = 0;
    (void)memset(&cam, 0, sizeof(struct cam_S));

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    COLT_Init();
    EBPL_Init();
#endif

    for(index = 0; index < CAFC_TURTLE_N_PTS; index++)
    {
        cafm_ego_path.turtle_points_m[index].x = -(si32)index * (si32)CAFC_MIN_DIST_TURTLE_PTS_MM;
        cafm_ego_path.turtle_points_m[index].y = 0;
    }

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    LCAM_Init();
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    DOWM_Init();
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    RCWM_Init();
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    MOIS_Init();
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    BSIS_Init();
#endif

    if(cam.cafm_error != CAPP_ERR_CFG_FAILED)
    {
        cam.cafm_error = CAPP_ERR_NONE;
        cam.cafm_state = DAPM_STATE_STANDBY;
    }

    /* Update module error codes and states */
    UpdateModuleStates(FALSE, cam.module_states);
}

void CAFM_Update(
    const struct CAFM_input_S* const p_input)
{
    if (cam.cafm_state != DAPM_STATE_ERROR)
    {
        struct CAFM_driver_hmi_input_S cam_hmi_input;
        struct cam_input_S cam_input;
        struct cam_output_S cam_output;

        const si32 veh_speed_si_100th_kph = (CAPP_DD_BACKWARD == p_input->p_odoc_output->driving_dir) ?
                                                        -(si32)p_input->p_odoc_output->veh_speed_100thkph :
                                                         (si32)p_input->p_odoc_output->veh_speed_100thkph;

        const f32 veh_speed_cm_s = (f32)veh_speed_si_100th_kph / 3.6f;

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        // f32 front_wheel_angle_rad;   // unused variables
        // f32 veh_vx_cmps;
        // f32 veh_vy_cmps;
        // f32 yaw_rate_rad_s;
#endif

        si16 yaw_rate_u16f_s = 0;
        si16 long_acc_mm_per_s2 = 0;
        si16 lat_acc_mm_per_s2 = 0;

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        XCAFM_Get_DriverHmiInput(&cam_hmi_input);
#endif
        if (FALSE != p_input->p_odoc_common_input->yaw_rate.valid)
        {
            yaw_rate_u16f_s = p_input->p_odoc_common_input->yaw_rate.yaw_rate_u16f_s;
        }

        if (FALSE != p_input->p_odoc_common_input->accelerations.long_acc.is_valid)
        {
            long_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.long_acc.acc_mm_per_s2;
        }

        if (FALSE != p_input->p_odoc_common_input->accelerations.lat_acc.is_valid)
        {
            lat_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.lat_acc.acc_mm_per_s2;
        }


#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON))
        struct idtRadarObject conv_obj_list;
        /* Set input */
        FillObjectList(&conv_obj_list,
                       veh_speed_cm_s,
                       ((f32)yaw_rate_u16f_s * MTLI_PI_F32) / MTLI_180DEG_U32INF32,
                       p_input->p_odoc_output->veh_pos_si32.timestamp_2us);
#endif /* ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON)) */

        /*********************************************
         * Host Model, Driver Model, Environment Model
         *********************************************/

        /* TUCA rear ego path */
        UpdateTurtlePointsCafm(cafm_ego_path.turtle_points_m, CAFC_TURTLE_N_PTS, CAFC_MIN_DIST_TURTLE_PTS_SQ_MM2, p_input->p_odoc_output);

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        /* COLT */
        cam_input.colt_input.odoc_output = p_input->p_odoc_output;
        cam_input.colt_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.colt_input.long_acc_mm_per_s2 = long_acc_mm_per_s2;
        cam_input.colt_input.lat_acc_mm_per_s2 = lat_acc_mm_per_s2;
        cam_input.colt_input.fcw_sensitivity    = cam_hmi_input.fcw_sensitivity;
        cam_output.colt_output.full_target_list = &cam.collision_target_list;
        cam_output.colt_output.side_target_list = &cam.side_collision_target_list;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        cam_output.colt_output.full_target_list_cv = &cam.collision_target_list_cv;
#endif

#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_RUNTIME_COLT_UPDATE);
#endif
        COLT_Update(&cam_input.colt_input, &cam_output.colt_output);
#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_RUNTIME_COLT_UPDATE);
#endif

#ifdef XCAFM_DBG_ENABLE
        cam.collision_target_info.ego_veh_speed_100thkph = p_input->p_odoc_output->veh_speed_100thkph;
#endif /* XCAFM_DBG_ENABLE */

        /*********************************************
         * Planning
         *********************************************/

        /* EBPL */
        cam_input.ebpl_input.collision_targets = cam_output.colt_output.full_target_list;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        cam_input.ebpl_input.collision_targets_cv = cam_output.colt_output.full_target_list_cv;
#endif
        cam_input.ebpl_input.timestamp_2us = p_input->p_odoc_output->veh_pos_si32.timestamp_2us;
        cam_input.ebpl_input.veh_driving_dir = p_input->p_odoc_output->driving_dir;
        cam_input.ebpl_input.veh_speed_100thkmh = p_input->p_odoc_output->veh_speed_100thkph;
        cam_input.ebpl_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.ebpl_input.long_acc_mm_per_s2 = long_acc_mm_per_s2;
        cam_input.ebpl_input.fcw_sensitivity = cam_hmi_input.fcw_sensitivity;

        cam_output.ebpl_output.brake_control = &cam.brake_control;

#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_RUNTIME_EBPL_UPDATE);
#endif
        EBPL_Update(&cam_input.ebpl_input, &cam_output.ebpl_output);

        // TODO: KLOCWORK BRAKE_TARGET_IDX CAN BE UNINITIALIZED, don't give id if error state?
        cam.collision_target_info.idx = cam_output.ebpl_output.brake_target_idx;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
       cam.collision_target_info_cv.idx = cam_output.ebpl_output.brake_target_idx_cv;
#endif
#ifdef XCAFM_DBG_ENABLE
        cam.collision_target_info.collision_target_type = EBPL_DbgGetCollisionTargetType();
#endif /* XCAFM_DBG_ENABLE */
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
        cam_input.dgaf_input.odoc_output = p_input->p_odoc_output;
        cam_input.dgaf_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.dgaf_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.dgaf_input.long_acc_mm_per_s2 = long_acc_mm_per_s2;
        cam_input.dgaf_input.lat_acc_mm_per_s2 = lat_acc_mm_per_s2;
        cam_input.dgaf_input.collision_track_id = cam.collision_target_list.coll_target_list[cam.collision_target_info.idx].object_data.id;
        cam_input.dgaf_input.is_collision_target_extended = cam_input.dgaf_input.collision_track_id < CAFC_PEDESTRIAN_ID_OFFSET;

        cam_output.dgaf_output.brake_control = &cam.brake_control_dgaf;
        DGAF_Update(&cam_input.dgaf_input, &cam_output.dgaf_output);
#endif
#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_RUNTIME_EBPL_UPDATE);
#endif
#endif
        /*********************************************
         * Control
         *********************************************/
        /* LCAS */
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
        cam_input.lcam_input.timestamp_2us = p_input->p_odoc_output->veh_pos_si32.timestamp_2us;
        cam_input.lcam_input.veh_driven_dist_mm = p_input->p_odoc_output->veh_pos_si32.s_mm;
        cam_input.lcam_input.current_vehicle_frame = p_input->p_odoc_output->veh_pos_si32.frame;

        if (CAPP_DD_BACKWARD == p_input->p_odoc_output->driving_dir)
        {
            cam_input.lcam_input.veh_speed_si_100th_kph = -(si32)p_input->p_odoc_output->veh_speed_100thkph;
        }
        else
        {
            cam_input.lcam_input.veh_speed_si_100th_kph = (si32)p_input->p_odoc_output->veh_speed_100thkph;
        }

        cam_input.lcam_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.lcam_input.object_list = &conv_obj_list;

#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_RUNTIME_LCAS_UPDATE);
#endif
        LCAM_Update(&cam_input.lcam_input);
#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_RUNTIME_LCAS_UPDATE);
#endif
#endif

        /* DOWS */
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
        cam_input.dowm_input.timestamp_2us = p_input->p_odoc_output->veh_pos_si32.timestamp_2us;
        cam_input.dowm_input.yaw_rate_u16f_s = yaw_rate_u16f_s;

        if (CAPP_DD_BACKWARD == p_input->p_odoc_output->driving_dir)
        {
            cam_input.dowm_input.veh_speed_si_100th_kph = -(si32)p_input->p_odoc_output->veh_speed_100thkph;
        }
        else
        {
            cam_input.dowm_input.veh_speed_si_100th_kph = (si32)p_input->p_odoc_output->veh_speed_100thkph;
        }

        cam_input.dowm_input.driving_dir = p_input->p_odoc_output->driving_dir;
        cam_input.dowm_input.gear_lever_position = p_input->p_odoc_common_input->gear_lever_pos;
        cam_input.dowm_input.Is_at_standstill = p_input->p_odoc_output->slow_standstill;

#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_RUNTIME_DOWS_UPDATE);
#endif
        DOWM_Update(&cam_input.dowm_input);
#if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_RUNTIME_DOWS_UPDATE);
#endif
#endif

        /* RCWA */
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
        struct RCWM_input_S rcwm_input;
        rcwm_input.odoc_ouput = p_input->p_odoc_output;
        rcwm_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        rcwm_input.long_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.long_acc.acc_mm_per_s2;

        RCWM_Update(&rcwm_input);

#endif

        /* MOIS */
#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
        cam_input.mois_input.collision_target_list = cam_output.colt_output.full_target_list;
        cam_input.mois_input.timestamp_2us = p_input->p_odoc_output->veh_pos_si32.timestamp_2us;
        cam_input.mois_input.odoc_output = p_input->p_odoc_output;
        cam_input.mois_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.mois_input.long_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.long_acc.acc_mm_per_s2;
        cam_input.mois_input.lat_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.lat_acc.acc_mm_per_s2;
        cam_input.mois_input.veh_driving_dir = p_input->p_odoc_output->driving_dir;
        cam_input.mois_input.gear_lever_pos = p_input->p_odoc_common_input->gear_lever_pos;
        cam_input.mois_input.veh_speed_100thkmh = p_input->p_odoc_output->veh_speed_100thkph;

        MOIS_Update(&cam_input.mois_input);
#endif



#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        cam_input.bsis_input.timestamp_2us = p_input->p_odoc_output->veh_pos_si32.timestamp_2us;
        cam_input.bsis_input.odoc_output = p_input->p_odoc_output;
        cam_input.bsis_input.yaw_rate_u16f_s = yaw_rate_u16f_s;
        cam_input.bsis_input.long_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.long_acc.acc_mm_per_s2;
        cam_input.bsis_input.lat_acc_mm_per_s2 = p_input->p_odoc_common_input->accelerations.lat_acc.acc_mm_per_s2;
        cam_input.bsis_input.gear_lever_pos = p_input->p_odoc_common_input->gear_lever_pos;
        cam_input.bsis_input.colt_target_lists = cam_output.colt_output.full_target_list;
        cam_input.bsis_input.driving_side = cam_hmi_input.driving_side;

        BSIS_Update(&cam_input.bsis_input, &cam_output.bsis_output);
#endif

        /* Update module error codes and states */
        UpdateModuleStates(TRUE, cam.module_states);
    }

#ifdef XCAFM_DBG_PRINT_ENABLE
    PrintDbgInfo(p_input);
#endif
}

enum DAPM_state_E CAFM_GetState(void)
{
    return cam.cafm_state;
}

enum CAPP_error_code_E CAFM_GetError(void)
{
    return cam.cafm_error;
}

void CAFM_GetStateData(struct DAPM_state_data_S* state_data)
{
    memset(state_data, 0, sizeof(*state_data));
    state_data->state = cam.cafm_state;
    state_data->error_code = cam.cafm_error;
    state_data->safety_flag = FALSE;
}

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void CAFC_GetCollisionTarget(
    struct CAFC_collision_target_S* const p_collision_target)
{
    if ((si16)cam.collision_target_info.idx < (OBJC_MAX_NUM_EXT_DYN_OBJS + OBJC_MAX_NUM_DYN_OBJECTS))
    {
        *p_collision_target = cam.collision_target_list.coll_target_list[cam.collision_target_info.idx];
    }
    else
    {
        (void) memset(p_collision_target, 0, sizeof(struct CAFC_collision_target_S));
    }
}

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
void CAFC_GetCollisionTargetCv(
    struct CAFC_collision_target_S* const p_collision_target)
{
    if ((si16)cam.collision_target_info_cv.idx < (OBJC_MAX_NUM_EXT_DYN_OBJS + OBJC_MAX_NUM_DYN_OBJECTS))
    {
        *p_collision_target = cam.collision_target_list_cv.coll_target_list[cam.collision_target_info_cv.idx];
    }
    else
    {
        (void) memset(p_collision_target, 0, sizeof(struct CAFC_collision_target_S));
    }
}
#endif

void CAFC_GetCollisionTargetList(
    struct CAFC_collision_target_list_S* const p_collision_target_list)
{
    *p_collision_target_list = cam.collision_target_list;
}

void CAFC_GetSideTargetList(struct CAFC_collision_target_list_S* const p_side_target_list)
{
    *p_side_target_list = cam.side_collision_target_list;
}

void CAFC_GetBrakeControlInfo(
    struct CAFC_brake_control_S* const p_brake_control)
{
    *p_brake_control = cam.brake_control;
}

# ifdef XCAFM_DBG_ENABLE
const struct CAFC_collision_target_info_S* CAFC_GetCollisionTargetInfo(void)
{
    return &cam.collision_target_info;
}

enum CAFC_collision_target_type_E CAFC_GetCollisionTargetType(void)
{
    return cam.collision_target_info.collision_target_type;
}

#  if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
const struct CAFC_collision_target_info_S* CAFC_GetCollisionTargetInfoCV(void)
{
    return &cam.collision_target_info_cv;
}

enum CAFC_collision_target_type_E CAFC_GetCollisionTargetTypeCv(void)
{
    return cam.collision_target_info_cv.collision_target_type;
}

bool_T IsBrakeControlOverwrittenByCvAeb(void)
{
    return cam.brake_control_from_cv;
}
#  endif /* (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON) */
# endif /* XCAFM_DBG_ENABLE */
#endif


#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON) || (F_DAS_CAFS_RCWA_1 == F_DAS_ON) || (F_DAS_CAFS_MOIS_1 == F_DAS_ON) || (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON))
void CAFC_GetAlertStatus(struct CAFC_alert_status_S* const p_alert_status)
{
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    LCAM_GetAlertStatus(&p_alert_status->bsw, &p_alert_status->cvw);
#else
    p_alert_status->bsw = 0;
    p_alert_status->cvw = 0;
#endif

#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
    p_alert_status->fcta = COLT_FctaGetAlertStatus();
#else
    p_alert_status->fcta = 0;
#endif

#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
    p_alert_status->rcta = COLT_RctaGetAlertStatus();
#else
    p_alert_status->rcta = 0;
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    p_alert_status->dows = DOWM_GetAlertStatus();
#else
    p_alert_status->dows = 0;
#endif

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    p_alert_status->rcw = RCWM_GetAlertStatus();
#else
    p_alert_status->rcw = 0;
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    p_alert_status->bsis = BSIS_GetAlertStatus();
#else  
    p_alert_status->bsis = 0;
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
     p_alert_status->mois = MOIS_GetAlertStatus();
#else
    p_alert_status->mois = 0;
#endif
}
#endif


void CAFC_SetObjectInfo(struct CAFC_alert_object_S* const object,
                        const u8 cta_track_id,
                        const u16 tte_ms,
                        const f32 host_speed_cmps,
                        const f32 host_yaw_rate_rad_s
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                        ,const bool_T external_tracker_mode
#endif
                        )
{
    if ((si16)cta_track_id < OBJC_MAX_NUM_EXT_DYN_OBJS)
    {
        /* This is a TREX object */
        struct OBJC_ext_dyn_object_S input_track;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        object->is_valid = (TRUE == external_tracker_mode) ?
                                OBJC_GetExtendedDynamicCvObj(&input_track, cta_track_id) :
                                OBJC_GetExtendedDynamicObj(&input_track, cta_track_id);
#else
        object->is_valid = OBJC_GetExtendedDynamicObj(&input_track, cta_track_id);
#endif
        if (object->is_valid)
        {
            object->id = cta_track_id;
            object->x_cm = MTLI_ConvFloorF32ToSi32(input_track.x_mm / 10.0f);
            object->y_cm = MTLI_ConvFloorF32ToSi32(input_track.y_mm / 10.0f);
            object->theta_u16f = MTLI_ConvRadToU16(MTLI_ConvDegToRad(input_track.theta_deg));
            object->length_cm = MTLI_ConvFloorF32ToU16(input_track.length_mm / 10.0f);
            object->width_cm = MTLI_ConvFloorF32ToU16(input_track.width_mm / 10.0f);
            object->rel_vel_x_cmps = input_track.rel_vel_x_cmps;
            object->rel_vel_y_cmps = input_track.rel_vel_y_cmps;
            object->tte_ms = tte_ms;
            object->classification = input_track.classification;
            object->existence_probability = MTLI_ConvFloorF32ToU8(100.0f - (input_track.dead_probability * 100.0f));
            object->long_acc_mm_p_s2 = MTLI_ConvFloorF32ToSi16(((input_track.acceleration) * 1000.0f) * cosf(MTLI_ConvDegToRad(input_track.theta_deg)));
            object->lat_acc_mm_p_s2 = MTLI_ConvFloorF32ToSi16(((input_track.acceleration) * 1000.0f) * sinf(MTLI_ConvDegToRad(input_track.theta_deg)));
        }
    }
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    else if ((si16)cta_track_id < CAFC_MAX_NUM_DYN_FEATURES)
    {
        /* This is a FUSD object */
        struct OBJC_dynamic_object_S input_pd;
        u16 cast_rslt = 0U;
        (void)MTLI_CastSi16ToU16(&cast_rslt, OBJC_MAX_NUM_EXT_DYN_OBJS);
        const OBJC_elm_T fusd_elm_idx = cta_track_id - cast_rslt;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        object->is_valid = (TRUE == external_tracker_mode) ?
                               OBJC_GetDynamicCvObject(&input_pd, fusd_elm_idx) :
                               OBJC_GetDynamicObject(&input_pd, fusd_elm_idx);
#else
        object->is_valid = OBJC_GetDynamicObject(&input_pd, fusd_elm_idx);
#endif

        if (object->is_valid)
        {
            const f32 abs_x_cmps = (f32)input_pd.abs_velocity_mm_s.x / 10.0f;
            const f32 abs_y_cmps = (f32)input_pd.abs_velocity_mm_s.y / 10.0f;

            object->id = (u8)CAFC_PEDESTRIAN_ID_OFFSET + (u8)fusd_elm_idx;
            object->x_cm = input_pd.pos_mm.x / 10;
            object->y_cm = input_pd.pos_mm.y / 10;
            object->theta_u16f = input_pd.orientation_u16f;
            object->length_cm = 0;
            object->width_cm = 0;
            object->rel_vel_x_cmps = MTLI_ConvRoundF32ToSi16((abs_x_cmps - host_speed_cmps) + ((f32)object->y_cm * host_yaw_rate_rad_s));
            object->rel_vel_y_cmps = MTLI_ConvRoundF32ToSi16(abs_y_cmps - ((f32)object->x_cm * host_yaw_rate_rad_s));
            object->tte_ms = tte_ms;
            object->classification = input_pd.type;
            object->existence_probability = input_pd.confidence;
        }
    }
#endif /* (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON) */
    else
    {
        object->is_valid = FALSE;
    }
}

void CAFC_GetRelativeRearEgoPath(struct CAFC_rear_ego_path_S* p_rear_ego_path_ego,
                                 const struct GL2D_frame32_S* p_current_frame)
{
    struct GL2D_trafo32_S trafo_world_to_veh;
    struct GL2D_frame32_S origin_frame;
    u8 pt_id;
    origin_frame.p.x = 0;
    origin_frame.p.y = 0;
    origin_frame.ang_u16f = 0;

    (void)GL2D_IplCalculateTrafo32(&trafo_world_to_veh, &origin_frame, p_current_frame);

    for (pt_id = 0; pt_id < CAFC_TURTLE_N_PTS; pt_id++)
    {
        (void)GL2D_TrafoPt32(&p_rear_ego_path_ego->turtle_points_m[pt_id], &cafm_ego_path.turtle_points_m[pt_id], &trafo_world_to_veh);
    }
}

u32 CAFM_GetZipyData(u8* const zpy_buffer, const u32 zpy_buffer_size)
{
    u32 current_serl_pos = 0;

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    {
        struct CAFC_collision_target_S coll_target;
        struct CAFC_brake_control_S brake_control;

        CAFC_GetCollisionTarget(&coll_target);
        CAFC_GetBrakeControlInfo(&brake_control);

        current_serl_pos += SERL_CAF_EncodeStruct_CAFC_collision_target_S(
                &zpy_buffer[current_serl_pos],
                zpy_buffer_size - current_serl_pos, &coll_target);

        current_serl_pos += SERL_CAF_EncodeStruct_CAFC_brake_control_S(
                &zpy_buffer[current_serl_pos],
                zpy_buffer_size - current_serl_pos, &brake_control);
    }
#endif /* ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON) || (F_DAS_CAFS_RCWA_1 == F_DAS_ON) || (F_DAS_CAFS_MOIS_1 == F_DAS_ON) || (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON))
    {
        struct CAFC_alert_status_S alert_status;

        CAFC_GetAlertStatus(&alert_status);

        current_serl_pos += SERL_CAF_EncodeStruct_CAFC_alert_status_S(
                &zpy_buffer[current_serl_pos],
                zpy_buffer_size - current_serl_pos, &alert_status);
    }
#endif

#if ((F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON))
    struct CAFC_cta_alert_info_S cta_alert;
    bool_T is_rcta_active = FALSE;

#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
    CAFC_GetRctaAlert(&cta_alert);
    is_rcta_active = cta_alert.is_active;
#endif /* (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
    /* RCTA & FCTA alerts cannot be active at the same time. So just send FCTA if RCTA is not active */
    if (is_rcta_active == FALSE)
    {
        CAFC_GetFctaAlert(&cta_alert);
    }
#endif /* (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

    if (cta_alert.is_active)
    {
        current_serl_pos += SERL_CAF_EncodeStruct_CAFC_cta_alert_info_S(
                &zpy_buffer[current_serl_pos],
                zpy_buffer_size - current_serl_pos, &cta_alert);
    }
#endif /* ((F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON)) */

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    struct CAFC_cta_alert_info_S dow_alert;
    CAFC_GetDowAlert(&dow_alert);

    current_serl_pos += SERL_CAF_EncodeStruct_CAFC_cta_alert_info_S(
                                    &zpy_buffer[current_serl_pos],
                                    zpy_buffer_size - current_serl_pos, &dow_alert);
#endif /* (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

    return current_serl_pos;
}



#ifdef XCAFM_DBG_PRINT_ENABLE
static void PrintDbgInfo(const struct CAFM_input_S* p_input)
{
    struct CAFC_collision_target_S target;

    CAFC_GetCollisionTarget(&target);

    const si32 veh_speed_si_100th_kph = (CAPP_DD_BACKWARD == p_input->p_odoc_output->driving_dir) ?
                                                    -p_input->p_odoc_output->veh_speed_100thkph :
                                                     p_input->p_odoc_output->veh_speed_100thkph;
    f32 speed_kmh = veh_speed_si_100th_kph /100;
    si16 yaw_rate_u16f_s = 0;
    if (FALSE != p_input->p_odoc_common_input->yaw_rate.valid)
    {
        yaw_rate_u16f_s = p_input->p_odoc_common_input->yaw_rate.yaw_rate_u16f_s;
    }
    f32 yaw_rate_deg = MTLI_ConvRadToDeg(yaw_rate_u16f_s * MTLI_PI_F32) / MTLI_180DEG_U32INF32;

    printf("STEP ID: %d \n\nODOY - Veh speed %g km/hr, Yaw rate: %g deg/s \n",
          stepIdForTargetCodeUse,
          (double)speed_kmh,
          (double) yaw_rate_deg);

    fflush(0);

    printf("COLT - Target: Track ID: %d, Prob: %d %%, x: %d mm, y: %d mm, theta: %f deg, Length: %d mm, Width: %d mm, DTC: %d cm \n",
           target.object_data.id,
           (u16)(target.object_data.existence_probability) * 100,
           (si16)target.object_data.x_cm,
           (si16)target.object_data.y_cm,
           (double)target.object_data.theta_u16f,
           (si16)target.object_data.length_cm,
           (si16)target.object_data.width_cm,
           target.distance_to_collision_cm);

    fflush(0);

    if (FALSE != cam.brake_control.valid)
    {
        printf("EBPL - Decel request %d cmps2, Decel state: %d \n",
                cam.brake_control.decel_request_cmps2,
                cam.brake_control.decel_state);

        fflush(0);
    }
}
#endif

