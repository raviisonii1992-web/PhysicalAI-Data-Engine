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

/** \file oncd_pedestrian_detection.c
 * \ingroup ONCD
 * \brief ONCD Pedestrian Detection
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
#include "oncd.h"
#include "DADI_full_cfg_S.h"
#include "oncd_dbg.h"
#include "oncd_polynomial_operations.h"
#include "oncd_pedestrian_detection.h"
#include "oncd_loc.h"

/******************************************************************************/
/*                            Include other headers                           */
/****************************************************************************/
#include "mtli.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"

#include "casp_obj.h"
#include "casp_lne.h"
#include "casp_ego.h"
#include "casp_rat.h"
#include "casp_mat.h"
#include "errt.h"

/**
 * \addtogroup ONCD
 * \{
 */

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

#define DEGREE_TO_MRAD (MTLI_PI_F32 * 1000.0F / 180.0F)

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

struct lane_info_S
{
    const struct MTLI_cubic_polynomial_f32_S *boundary_poly;
    enum CASP_lane_id_E lane;
    bool_T boundary_valid;
};

struct vru_search_info_S
{
    si16 x_cm;
    u8 obj_ind;
    bool_T found;
};

struct vru_search_infos_S
{
    struct vru_search_info_S nearest_ego_lane_vru;
    struct vru_search_info_S nearest_adj_lane_left_vru;
    struct vru_search_info_S nearest_adj_lane_right_vru;
};


/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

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

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
/**
 * \brief Conversion from u8 to boolean
 */
static INLINE bool_T isTrue(u8 val)
{
   return (1U <= val);
}
/**
 * \brief Select the relevant boundary depending on driving side
 *
 * \param[in]  road_model
 * \return result
 */
/**
 * \brief Calculate interpolated value
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 * \req{30180_SWReqSpec_ADSP_Rating, 342}
 *
 * \param[in]  l_x1
 * \param[in]  l_y1
 * \param[in]  l_x2
 * \param[in]  l_y2
 * \param[in]  l_x
 * \return result
 */
static si16 Interpolate(si16 l_x1, si16 l_y1, si16 l_x2, si16 l_y2, si16 l_x)
{
    si16 slope = 0;
    if ((l_x2 - l_x1) > 0)
    {
        slope = (l_y2 - l_y1) / (l_x2 - l_x1);
    }
    else
    {
        XONCD_ERRT(FALSE, ERRT_LOW);
    }
    return l_y1 + (slope * (l_x - l_x1));
}

/**
 * \brief Check relevance of pedestrian in regards of his motion.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 338}
 * \req{30180_SWReqSpec_ADSP_Rating, 339}
 * \req{30180_SWReqSpec_ADSP_Rating, 340}
 *
 * \param[in]  obj
 * \param[in]  host_state
 * \param[in]  full_config
 * \return result
 */
static enum ONCD_vru_not_relev_reas_E CheckObjectMotionRelevancy(
    const struct CASP_dynamic_object_S *obj,
    const struct CASP_host_state_base_S *host_state,
    const struct ONCD_full_config_S *full_config
    )
{
    enum ONCD_vru_not_relev_reas_E result = ONCD_NR_RELEVANT;
    bool_T check_velocity = TRUE;
    f32 yaw_rate_mradps = host_state->yaw_rate_degps * DEGREE_TO_MRAD;
    if ((TRUE == isTrue(full_config->calibration->check_motion_type)) && (CASP_MT_DYNAMIC != obj->motion_type))
    {
        check_velocity = FALSE;
    }
    else
    {
        /* do nothing */
    }

    /* if ego is turning, check x and y velocity separately */
    if ((MTLI_AbsF32(yaw_rate_mradps) < full_config->calibration->abs_yaw_rate_thrsh_turn_mradps)
        && (TRUE == check_velocity))
    {
        f32 abs_vru_vel_cmps = (f32)obj->vel_with_covar_matrix.abs_x_cmps;
        f32 abs_x_cmps_sqr = abs_vru_vel_cmps * abs_vru_vel_cmps;
        f32 abs_y_cmps_sqr = (f32)obj->vel_with_covar_matrix.abs_y_cmps
                                    * (f32)obj->vel_with_covar_matrix.abs_y_cmps;
        bool_T sqrt_worked = MTLI_SqrtF32(&abs_vru_vel_cmps, abs_x_cmps_sqr + abs_y_cmps_sqr);
        XONCD_ERRT(sqrt_worked == TRUE, ERRT_ASSERT);
        /* only with low absolute speed */
        if (abs_vru_vel_cmps >= (f32)full_config->calibration->max_abs_vru_vel_cmps)
        {
            result = ONCD_NR_TOT_VEL;
        }
        else
        {
            /* do nothing */
        }
    }
    else if (TRUE == check_velocity)
    {
        if (MTLI_AbsSatSi16(obj->vel_with_covar_matrix.abs_x_cmps) >
            full_config->calibration->max_abs_vru_x_vel_cmps)
        {
            result = ONCD_NR_X_VEL;
        }
        else if (MTLI_AbsSatSi16(obj->vel_with_covar_matrix.abs_y_cmps) >
            full_config->calibration->max_abs_vru_y_vel_cmps)
        {
            if ((yaw_rate_mradps > 0.0F)
                && (obj->vel_with_covar_matrix.abs_y_cmps >
                    full_config->calibration->max_abs_vru_y_vel_turn_cmps))
            {
                result = ONCD_NR_Y_VEL;
            }
            else if ((yaw_rate_mradps < 0.0F)
                && (obj->vel_with_covar_matrix.abs_y_cmps < ((-1)*
                    full_config->calibration->max_abs_vru_y_vel_turn_cmps)))
            {
                result = ONCD_NR_Y_VEL;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }

    return result;
}

/**
 * \brief Calculate shifted lane boundary at vulnerable road user position.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 *
 * \param[in]  full_config
 * \param[in]  relevant_lane_info
 * \param[in]  obj
 * \param[out]  left_shifted_lm_y_m
 * \param[out]  right_shifted_lm_y_m
 */
static void ComputeShiftedLaneBoundaryPos(
    const struct ONCD_full_config_S *full_config,

    const struct CASP_dynamic_object_S *obj,
    f32 *left_shifted_lm_y_m,
    f32 *right_shifted_lm_y_m)
{
    f32 zone_offset_at_vru_pos_m = (f32)Interpolate(full_config->calibration->vru_zone_x_min_cm,
        full_config->calibration->vru_zone_offset_near_cm,
        full_config->calibration->vru_zone_x_max_cm, full_config->calibration->vru_zone_offset_far_cm,
        obj->box.pos_with_covar_matrix.x_cm)
        * MTLI_CM_TO_M_F32;

    *left_shifted_lm_y_m += zone_offset_at_vru_pos_m;
    *right_shifted_lm_y_m -= zone_offset_at_vru_pos_m;
}

/**
 * \brief Get lane ID of the object by using the marking.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 *
 * \param[in]  obj
 * \param[in]  road_model
 * \param[in]  full_config
 * \param[in]  relevant_lane_info
 * \return result
 */
static enum CASP_lane_id_E GetObjLaneIdUsingMarking(
    const struct CASP_dynamic_object_S *obj,
    const struct CASP_road_model_S *road_model,
    const struct ONCD_full_config_S *full_config
    )
{
    enum CASP_lane_id_E result;
    f32 obj_x_m = (f32)obj->box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32;
    f32 obj_y_m = (f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32;

    f32 left_shifted_lm_y_m = ONCD_EvaluateLaneBoundaryPoly(
        &road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial, obj_x_m);
    f32 right_shifted_lm_y_m = ONCD_EvaluateLaneBoundaryPoly(
        &road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial, obj_x_m);
    ComputeShiftedLaneBoundaryPos(full_config, obj, &left_shifted_lm_y_m, &right_shifted_lm_y_m);
    if ((obj_y_m >= left_shifted_lm_y_m) && (CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_L].type)
        && (road_model->boundaries[CASP_BOUNDARY_IDX_L].unextended_detect_end_m >= (u8)obj_x_m))
    {
        result = CASP_LI_LEFT;
    }
    else if ((obj_y_m <= right_shifted_lm_y_m) && (CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_R].type)
        && (road_model->boundaries[CASP_BOUNDARY_IDX_R].unextended_detect_end_m >= (u8)obj_x_m))
    {
        result = CASP_LI_RIGHT;
    }
    else if (((obj_y_m < left_shifted_lm_y_m) && (obj_y_m > right_shifted_lm_y_m))
        && ((CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_L].type)
            && (CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_R].type))
        && ((road_model->boundaries[CASP_BOUNDARY_IDX_L].unextended_detect_end_m >= (u8)obj_x_m)
            || (road_model->boundaries[CASP_BOUNDARY_IDX_R].unextended_detect_end_m >= (u8)obj_x_m)))
    {
        result = CASP_LI_EGO;
    }
    else
    {
        result = CASP_LI_UNKNOWN;
    }
    return result;
}

/**
 * \brief Get lane ID of the object.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 *
 * \param[in]  obj
 * \param[in]  road_model
 * \param[in]  dyn_obj_enrichment
 * \param[in]  full_config
 * \return result
 */
static enum CASP_lane_id_E FindObjLaneId(
    const struct CASP_dynamic_object_S *obj,
    const struct CASP_road_model_S *road_model,
    const struct CASP_dyn_obj_enrichment_S* dyn_obj_enrichment,
    const struct ONCD_full_config_S *full_config
    )
{
    enum CASP_lane_id_E result;
    if (TRUE == isTrue(full_config->calibration->use_lane_assignment))
    {
        result = dyn_obj_enrichment->lane_assignment;
    }
    else
    {
        result = GetObjLaneIdUsingMarking(obj, road_model, full_config);
    }
    return result;
}

/**
 * \brief Check if object is in a relevant lane.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 *
 * \param[in]  obj_lane_id
 * \return result
 */
static enum ONCD_vru_not_relev_reas_E CheckObjectLaneRelevancy(
    const enum CASP_lane_id_E obj_lane_id
    )
{
    enum ONCD_vru_not_relev_reas_E result;
    if((CASP_LI_LEFT == obj_lane_id) || (CASP_LI_RIGHT == obj_lane_id) || (CASP_LI_EGO == obj_lane_id))
    {
        result = ONCD_NR_RELEVANT;
    }
    else
    {
        result = ONCD_NR_LANE;
    }
    return result;
}

/**
 * \brief Check if vulnerable road user is in a relevant zone.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 342}
 *
 * \param[in]  x_obj_cm
 * \param[in]  y_obj_m
 * \param[in]  full_config
 * \param[in]  relevant_lane_info
 * \param[in]  obj_lane_id
 * \return result
 */
static enum ONCD_vru_not_relev_reas_E CheckObjectZoneRelevancy(
    const si16 x_obj_cm,
    const f32 y_obj_m,
    const struct ONCD_full_config_S *full_config,
    const struct lane_info_S *relevant_lane_info,
    const enum CASP_lane_id_E obj_lane_id
    )
{
    enum ONCD_vru_not_relev_reas_E result;
    f32 zone_width_at_vru_pos_m = (f32)Interpolate(
        full_config->calibration->vru_zone_x_min_cm, full_config->calibration->vru_zone_width_near_cm,
        full_config->calibration->vru_zone_x_max_cm, full_config->calibration->vru_zone_width_far_cm, x_obj_cm)
        * MTLI_CM_TO_M_F32;
    f32 zone_offset_at_vru_pos_m = (f32)Interpolate(full_config->calibration->vru_zone_x_min_cm,
        full_config->calibration->vru_zone_offset_near_cm, full_config->calibration->vru_zone_x_max_cm,
        full_config->calibration->vru_zone_offset_far_cm, x_obj_cm) * MTLI_CM_TO_M_F32;
    f32 y_marking_m = ONCD_EvaluateLaneBoundaryPoly(relevant_lane_info->boundary_poly,
        (f32)x_obj_cm * MTLI_CM_TO_M_F32);
    if (obj_lane_id == CASP_LI_LEFT)
    {
        f32 y_marking_shifted_m = y_marking_m + zone_offset_at_vru_pos_m;
        if ((y_obj_m < y_marking_shifted_m) || (y_obj_m >(y_marking_shifted_m + zone_width_at_vru_pos_m)))
        {
            result = ONCD_NR_TOO_FAR_Y;
        }
        else
        {
            result = ONCD_NR_RELEVANT;
        }
    }
    else
    {
        f32 y_marking_shifted_m = y_marking_m - zone_offset_at_vru_pos_m;
        if ((y_obj_m > y_marking_shifted_m) || (y_obj_m < (y_marking_shifted_m - zone_width_at_vru_pos_m)))
        {
            result = ONCD_NR_TOO_FAR_Y;
        }
        else
        {
            result = ONCD_NR_RELEVANT;
        }
    }
    return result;
}

/**
 * \brief Check if vulnerable road user is relevant.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 337}
 * \req{30180_SWReqSpec_ADSP_Rating, 338}
 * \req{30180_SWReqSpec_ADSP_Rating, 339}
 * \req{30180_SWReqSpec_ADSP_Rating, 340}
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 * \req{30180_SWReqSpec_ADSP_Rating, 342}
 * \req{30180_SWReqSpec_ADSP_Rating, 343}
 *
 * \param[in]  host_state
 * \param[in]  obj
 * \param[in]  full_config
 * \param[in]  obj_lane_id
 * \param[in]  left_lane_info
 * \param[in]  right_lane_info
 * \return result
 */
static enum ONCD_vru_not_relev_reas_E CheckObjectRelevancy(
    const struct CASP_host_state_base_S *host_state,
    const struct CASP_dynamic_object_S *obj,
    const struct ONCD_full_config_S *full_config,
    const enum CASP_lane_id_E obj_lane_id,
    const struct lane_info_S *left_lane_info,
    const struct lane_info_S *right_lane_info
    )
{
    enum ONCD_vru_not_relev_reas_E result = ONCD_NR_RELEVANT;
    si16 x_obj_cm = obj->box.pos_with_covar_matrix.x_cm;
    f32 y_obj_m = (f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32;


    /* only pedestrians and cyclists */
    if (  (CASP_C_PEDESTRIAN == obj->classification_info.classification)
        ||(CASP_C_BICYCLE == obj->classification_info.classification)
       )
    {
        /* Do nothing */
    }
    else
    {
        result = ONCD_NR_CLASS;
    }

    if (ONCD_NR_RELEVANT == result)
    {
        result = CheckObjectMotionRelevancy(obj, host_state, full_config);
    }
    else {}
    /* in the ego lane or in the adjacent lane */
    if (ONCD_NR_RELEVANT == result)
    {
        result = CheckObjectLaneRelevancy(obj_lane_id);
    }
    else {}
    /* only in configured range */
    if ((ONCD_NR_RELEVANT == result)
        && ((obj->box.pos_with_covar_matrix.x_cm < full_config->calibration->vru_zone_x_min_cm)
            || (obj->box.pos_with_covar_matrix.x_cm > full_config->calibration->vru_zone_x_max_cm)))
    {
        result = ONCD_NR_TOO_FAR_X;
    }
    else {}
    /* if in the adjacent lane, then only in the specified area */
    if ((ONCD_NR_RELEVANT == result) && (TRUE == isTrue(full_config->calibration->filter_adj_lane_vru_by_y))
        && (obj_lane_id == CASP_LI_LEFT))
    {
        if(left_lane_info->boundary_valid)
        {
            result = CheckObjectZoneRelevancy(x_obj_cm, y_obj_m, full_config, left_lane_info, obj_lane_id);
        }
        else
        {
            result = ONCD_NR_TOO_FAR_Y;
        }
    }
    else if ((ONCD_NR_RELEVANT == result) && (TRUE == isTrue(full_config->calibration->filter_adj_lane_vru_by_y))
             && (obj_lane_id == CASP_LI_RIGHT))
    {

        if(right_lane_info->boundary_valid)
        {
            result = CheckObjectZoneRelevancy(x_obj_cm, y_obj_m, full_config, right_lane_info, obj_lane_id);
        }
        else
        {
            result = ONCD_NR_TOO_FAR_Y;
        }
    }
    else
    {
        /* pedestrian is in ego lane or all adjacent lane pedestrians are configured to be relevant */
    }
    return result;
}

/**
 * \brief Get nearest ego lane and nearest adjacent lane pedestrians.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 337}
 * \req{30180_SWReqSpec_ADSP_Rating, 338}
 * \req{30180_SWReqSpec_ADSP_Rating, 339}
 * \req{30180_SWReqSpec_ADSP_Rating, 340}
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 * \req{30180_SWReqSpec_ADSP_Rating, 342}
 * \req{30180_SWReqSpec_ADSP_Rating, 343}
 * \req{30180_SWReqSpec_ADSP_Rating, 344}
 * \req{30180_SWReqSpec_ADSP_Rating, 345}
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  input
 * \param[in]  full_config
 * \param[out] p_result
 */
static void FindVrus(
    const struct ONCD_input_S *input,
    const struct ONCD_full_config_S *full_config,
    struct vru_search_infos_S* p_result
    )
{
    u8 num_dyn_objects = MTLI_MinU8(input->dynamic_object_list->num_objects, CASP_EMOD_MAX_NUM_OBJECTS);
    struct lane_info_S left_lane_info;
    struct lane_info_S right_lane_info;
    left_lane_info.boundary_poly = &input->road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial;
    left_lane_info.boundary_valid =input->road_model->boundaries[CASP_BOUNDARY_IDX_L].type != CASP_BT_NONE;
    left_lane_info.lane = CASP_LI_LEFT;
    right_lane_info.boundary_poly = &input->road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial;
    right_lane_info.boundary_valid = input->road_model->boundaries[CASP_BOUNDARY_IDX_R].type != CASP_BT_NONE;
    right_lane_info.lane = CASP_LI_RIGHT;

    XONCD_ERRT(num_dyn_objects == input->dynamic_object_list->num_objects, ERRT_HIGH);
    if(left_lane_info.boundary_valid || right_lane_info.boundary_valid)
    {
        u8 obj_index;
        for (obj_index = 0; obj_index < num_dyn_objects; ++obj_index)
        {
            const struct CASP_dynamic_object_S *obj = &input->dynamic_object_list->objects[obj_index];
            enum CASP_lane_id_E obj_lane_id = FindObjLaneId(obj,
                input->road_model,
                &input->dyn_obj_enrichment_list->object_enrichment[obj_index],
                full_config
                );
            if (ONCD_NR_RELEVANT == CheckObjectRelevancy(input->host_state_gen, obj, full_config,
                obj_lane_id, &left_lane_info, &right_lane_info))
            {
                if (obj_lane_id == CASP_LI_EGO)
                {
                    p_result->nearest_ego_lane_vru.found = TRUE;
                    if (obj->box.pos_with_covar_matrix.x_cm < p_result->nearest_ego_lane_vru.x_cm)
                    {
                       p_result->nearest_ego_lane_vru.x_cm = obj->box.pos_with_covar_matrix.x_cm;
                       p_result->nearest_ego_lane_vru.obj_ind = obj_index;
                    }
                    else
                    {
                       /* not the nearest vru */
                    }
                }
                else if (obj_lane_id == CASP_LI_LEFT)
                {
                    p_result->nearest_adj_lane_left_vru.found = TRUE;
                    if (obj->box.pos_with_covar_matrix.x_cm < p_result->nearest_adj_lane_left_vru.x_cm)
                    {
                       p_result->nearest_adj_lane_left_vru.x_cm = obj->box.pos_with_covar_matrix.x_cm;
                       p_result->nearest_adj_lane_left_vru.obj_ind = obj_index;
                    }
                    else
                    {
                       /* not the nearest vru */
                    }

                }
                else if (obj_lane_id == CASP_LI_RIGHT)
                {
                    p_result->nearest_adj_lane_right_vru.found = TRUE;
                    if (obj->box.pos_with_covar_matrix.x_cm < p_result->nearest_adj_lane_right_vru.x_cm)
                    {
                       p_result->nearest_adj_lane_right_vru.x_cm = obj->box.pos_with_covar_matrix.x_cm;
                       p_result->nearest_adj_lane_right_vru.obj_ind = obj_index;
                    }
                    else
                    {
                       /* not the nearest vru */
                    }
                }
                else
                {
                    /* not the relevant lane */
                }

            }
            else
            {
                /* ignore non-vrus, or non-relevant vrus */
            }
        }
    }
    else
    {
        /* no search without valid boundary*/
    }
}

/**
 * \brief Extract vru information from dynamic object information.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  vru_obj
 * \param[in]  full_config
 * \param[out]  vru_info
 */
static void ExtractVruInfoFromObj(
    const struct CASP_dynamic_object_S *vru_obj,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_vru_info_S *vru_info
    )
{
    f32 rel_vel_cmps = MTLI_AbsF32((f32)vru_obj->vel_with_covar_matrix.rel_x_cmps);
    bool_T vel_zero = MTLI_IsZeroF32(rel_vel_cmps);
    f32 ttc_s;
    vru_info->exists = TRUE;
    vru_info->id = vru_obj->track.id;
    vru_info->speed_status = vru_obj->motion_type;
    vru_info->x_pos_cm = vru_obj->box.pos_with_covar_matrix.x_cm;
    vru_info->y_pos_cm = vru_obj->box.pos_with_covar_matrix.y_cm;
    vru_info->vel_with_covar_matrix = vru_obj->vel_with_covar_matrix;
    vru_info->object_classification = vru_obj->classification_info.classification;
    if (FALSE == vel_zero)
    {
        si16 offset_rear_axle_front_bump_cm = (si16)full_config->variant->veh_dimensions.dist_cam_to_rear_axis_cm
            + (si16)full_config->variant->veh_dimensions.dist_cam_to_front_bumper_cm;
        ttc_s = ((f32)vru_obj->box.pos_with_covar_matrix.x_cm- (f32)offset_rear_axle_front_bump_cm)
                    / rel_vel_cmps;
    }
    else
    {
        ttc_s = (MTLI_U16_MAX_F32 * MTLI_MSEC_TO_SEC_F32) - 1.f;
    }
    vru_info->ttc_ms = MTLI_ConvRoundF32ToU16(ttc_s * MTLI_SEC_TO_MSEC_F32);
}

/**
 * \brief Update vulnerable road user information.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  actual_vru_info
 * \param[out]  stored_vru_info
 */
static void ActualizeVruInfo(
    const struct ONCD_vru_info_S *actual_vru_info,
    struct ONCD_vru_info_S *stored_vru_info)
{
    u8 cycles_until_output = stored_vru_info->num_cycles_until_output;
    u8 cycles_hold_output = stored_vru_info->num_cycles_hold_output;
    *stored_vru_info = *actual_vru_info;
    stored_vru_info->num_cycles_until_output = cycles_until_output;
    stored_vru_info->num_cycles_hold_output = cycles_hold_output;
}

/**
 * \brief Check if both vulnerable road users have the same ID.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  vru1
 * \param[in]  vru2
 * \return result
 */
static bool_T IsSameVru(
    const struct ONCD_vru_info_S *vru1,
    const struct ONCD_vru_info_S *vru2)
{
    bool_T result;
    result = (vru1->exists == TRUE) && (vru2->exists == TRUE);
    result = result && (vru1->id == vru2->id);
    return result;
}

/**
 * \brief Update vulnerable road user information.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  vru_search_info
 * \param[in]  dynamic_object_list
 * \param[in]  full_config
 * \param[out]  stored_tentative_vru
 * \param[out]  stored_reported_vru
 */
static void UpdateStoredVru(
    const struct vru_search_info_S *vru_search_info,
    const struct CASP_gen_dynamic_object_list_S *dynamic_object_list,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_vru_info_S *stored_tentative_vru,
    struct ONCD_vru_info_S *stored_reported_vru
    )
{
    if (TRUE == vru_search_info->found)
    {
        struct ONCD_vru_info_S found_vru = { 0 };
        found_vru.id = U8_MAX;
        ExtractVruInfoFromObj(&dynamic_object_list->objects[vru_search_info->obj_ind], full_config,
            &found_vru);
        if ((TRUE == stored_tentative_vru->exists) && (stored_tentative_vru->id == found_vru.id))
        {
            ActualizeVruInfo(&found_vru, stored_tentative_vru);
            if (stored_tentative_vru->num_cycles_until_output > 0U)
            {
                --stored_tentative_vru->num_cycles_until_output;
            }
            else
            {
                /* do not decrement zero */
            }
        }
        else
        {
            *stored_tentative_vru = found_vru;
            stored_tentative_vru->num_cycles_hold_output
                = full_config->calibration->num_cycles_hold_vru;
            stored_tentative_vru->num_cycles_until_output
                = full_config->calibration->min_vru_cycle_age_for_output;
        }

        if ((FALSE == IsSameVru(stored_tentative_vru, stored_reported_vru))
            && (TRUE == stored_tentative_vru->exists)
            && (stored_tentative_vru->num_cycles_until_output == 0U))
        {
            *stored_reported_vru = *stored_tentative_vru;
        }
        else
        {
            /* tentative vulnerable road user doesn't exist, or is not ready to be output, or is already output */
        }

        if (TRUE == stored_reported_vru->exists)
        {
            if (stored_reported_vru->id == stored_tentative_vru->id)
            {
                /*currently reported vulnerable road user is still detected*/
                stored_reported_vru->num_cycles_hold_output = full_config->calibration->num_cycles_hold_vru;
                ActualizeVruInfo(stored_tentative_vru, stored_reported_vru);
            }
            else
            {
                /*currently reported vulnerable road user is not detected*/
                if (stored_reported_vru->num_cycles_hold_output > 0U)
                {
                    --stored_reported_vru->num_cycles_hold_output;
                }
                else
                {
                    stored_reported_vru->exists = FALSE;
                }
            }
        }
        else
        {
            /* nothing is output about the vulnerable road user */
        }
    }
    else
    {
        stored_tentative_vru->exists = FALSE;
        if (TRUE == stored_reported_vru->exists)
        {
            if (stored_reported_vru->num_cycles_hold_output > 0U)
            {
                --stored_reported_vru->num_cycles_hold_output;
            }
            else
            {
                stored_reported_vru->exists = FALSE;
            }
        }
        else
        {
            /* nothing is output about the vulnerable road user */
        }
    }
}

/**
 * \brief Update stored nearest ego lane and nearest adjacent lane vulnerbale road users.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 346}
 * \req{30180_SWReqSpec_ADSP_Rating, 347}
 * \req{30180_SWReqSpec_ADSP_Rating, 348}
 * \req{30180_SWReqSpec_ADSP_Rating, 349}
 *
 * \param[in]  search_infos
 * \param[in]  dynamic_object_list
 * \param[in]  full_config
 * \param[out]  stored_vru_infos
 */
static void UpdateStoredVrus(
    const struct vru_search_infos_S* search_infos,
    const struct CASP_gen_dynamic_object_list_S *dynamic_object_list,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_vru_infos_S *stored_vru_infos
    )
{
    UpdateStoredVru(&search_infos->nearest_ego_lane_vru, dynamic_object_list, full_config,
        &stored_vru_infos->tentative_ego_lane_vru,
        &stored_vru_infos->reported_ego_lane_vru);
    UpdateStoredVru(&search_infos->nearest_adj_lane_left_vru, dynamic_object_list, full_config,
        &stored_vru_infos->tentative_left_lane_vru,
        &stored_vru_infos->reported_left_lane_vru);
    UpdateStoredVru(&search_infos->nearest_adj_lane_right_vru, dynamic_object_list, full_config,
        &stored_vru_infos->tentative_right_lane_vru,
        &stored_vru_infos->reported_right_lane_vru);
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
* \brief Determine the closest vulnerbale rod users in the ego and adjacent lanes and all the relevant info
*
* \param[in]  input                         ONCD input
* \param[in]  full_config                   ONCD configuration
* \param[in,out] stored_vru_infos    persistent info about detected vulnerable road users,
*                                               will be updated if there are changes in the detection
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 337}
* \req{30180_SWReqSpec_ADSP_Rating, 338}
* \req{30180_SWReqSpec_ADSP_Rating, 339}
* \req{30180_SWReqSpec_ADSP_Rating, 340}
* \req{30180_SWReqSpec_ADSP_Rating, 640}
* \req{30180_SWReqSpec_ADSP_Rating, 342}
* \req{30180_SWReqSpec_ADSP_Rating, 343}
* \req{30180_SWReqSpec_ADSP_Rating, 344}
* \req{30180_SWReqSpec_ADSP_Rating, 345}
* \req{30180_SWReqSpec_ADSP_Rating, 346}
* \req{30180_SWReqSpec_ADSP_Rating, 347}
* \req{30180_SWReqSpec_ADSP_Rating, 348}
* \req{30180_SWReqSpec_ADSP_Rating, 349}
*
* \verification
* \vrevw
* \vunit
*/
void ONCD_DetectVrus(
    const struct ONCD_input_S *input,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_vru_infos_S *stored_vru_infos
    )
{
    struct vru_search_infos_S search_infos = { { SI16_MAX, 0, FALSE },
                                                      { SI16_MAX, 0, FALSE },
                                                      { SI16_MAX, 0, FALSE } };
    FindVrus(input, full_config, &search_infos);
    UpdateStoredVrus(&search_infos, input->dynamic_object_list, full_config, stored_vru_infos);
}

/**
* \brief Populate ONCD output from the pedestrian info
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 346}
* \req{30180_SWReqSpec_ADSP_Rating, 347}
* \req{30180_SWReqSpec_ADSP_Rating, 348}
* \req{30180_SWReqSpec_ADSP_Rating, 349}
*
* \param[in]  stored_vru_infos    persistent info about detected pedestrians
* \param[out] oncoming_vehicle_info      ONCD output to be populated
*/
void ONCD_PopulateVruOutput(
    const struct ONCD_vru_infos_S *stored_vru_infos,
    struct CASP_vru_lane_info_S* vru_lane_info
    )
{
    vru_lane_info->ego_lane.is_in_lane = stored_vru_infos->reported_ego_lane_vru.exists;
    if (TRUE == stored_vru_infos->reported_ego_lane_vru.exists)
    {
        const struct ONCD_vru_info_S* ego_lane_vru =
            &stored_vru_infos->reported_ego_lane_vru;
        vru_lane_info->ego_lane.abs_vel_cmps = ego_lane_vru->vel_with_covar_matrix.abs_x_cmps;
        vru_lane_info->ego_lane.ttc_in_lane_ms = ego_lane_vru->ttc_ms;
        vru_lane_info->ego_lane.y_pos_in_lane_cm= ego_lane_vru->y_pos_cm;
        vru_lane_info->ego_lane.id_in_lane = ego_lane_vru->id;
        vru_lane_info->ego_lane.object_classification = ego_lane_vru->object_classification;
        vru_lane_info->ego_lane.speed_status = ego_lane_vru->speed_status;

    }
    else
    {
        vru_lane_info->ego_lane.abs_vel_cmps = 0;
        vru_lane_info->ego_lane.ttc_in_lane_ms = U16_MAX;
        vru_lane_info->ego_lane.y_pos_in_lane_cm = 0;
        vru_lane_info->ego_lane.id_in_lane = U8_MAX;
        vru_lane_info->ego_lane.object_classification = CASP_C_UNKNOWN;
        vru_lane_info->ego_lane.speed_status = CASP_MT_UNKNOWN;
    }
     vru_lane_info->adj_lane_left.is_in_lane =
             stored_vru_infos->reported_left_lane_vru.exists;
    if (TRUE == stored_vru_infos->reported_left_lane_vru.exists)
    {
        const struct ONCD_vru_info_S* adj_lane_left_vru =
            &stored_vru_infos->reported_left_lane_vru;
        vru_lane_info->adj_lane_left.abs_vel_cmps = adj_lane_left_vru->vel_with_covar_matrix.abs_x_cmps;
        vru_lane_info->adj_lane_left.ttc_in_lane_ms = adj_lane_left_vru->ttc_ms;
        vru_lane_info->adj_lane_left.y_pos_in_lane_cm = adj_lane_left_vru->y_pos_cm;
        vru_lane_info->adj_lane_left.speed_status = adj_lane_left_vru->speed_status;
        vru_lane_info->adj_lane_left.id_in_lane = adj_lane_left_vru->id;
        vru_lane_info->adj_lane_left.object_classification = adj_lane_left_vru->object_classification;

    }
    else
    {
        vru_lane_info->adj_lane_left.abs_vel_cmps = 0;
        vru_lane_info->adj_lane_left.ttc_in_lane_ms = U16_MAX;
        vru_lane_info->adj_lane_left.y_pos_in_lane_cm = 0;
        vru_lane_info->adj_lane_left.speed_status = CASP_MT_UNKNOWN;
        vru_lane_info->adj_lane_left.id_in_lane = U8_MAX;
        vru_lane_info->adj_lane_left.object_classification = CASP_C_UNKNOWN;

    }
    vru_lane_info->adj_lane_right.is_in_lane =
            stored_vru_infos->reported_right_lane_vru.exists;
   if (TRUE == stored_vru_infos->reported_right_lane_vru.exists)
   {
       const struct ONCD_vru_info_S* adj_lane_right_vru =
           &stored_vru_infos->reported_right_lane_vru;
       vru_lane_info->adj_lane_right.abs_vel_cmps = adj_lane_right_vru->vel_with_covar_matrix.abs_x_cmps;
       vru_lane_info->adj_lane_right.ttc_in_lane_ms = adj_lane_right_vru->ttc_ms;
       vru_lane_info->adj_lane_right.y_pos_in_lane_cm = adj_lane_right_vru->y_pos_cm;
       vru_lane_info->adj_lane_right.speed_status = adj_lane_right_vru->speed_status;
       vru_lane_info->adj_lane_right.id_in_lane = adj_lane_right_vru->id;
       vru_lane_info->adj_lane_right.object_classification = adj_lane_right_vru->object_classification;
   }
   else
   {
       vru_lane_info->adj_lane_right.abs_vel_cmps = 0;
       vru_lane_info->adj_lane_right.ttc_in_lane_ms = U16_MAX;
       vru_lane_info->adj_lane_right.y_pos_in_lane_cm = 0;
       vru_lane_info->adj_lane_right.speed_status = CASP_MT_UNKNOWN;
       vru_lane_info->adj_lane_right.id_in_lane = U8_MAX;
       vru_lane_info->adj_lane_right.object_classification = CASP_C_UNKNOWN;

   }
}

#ifdef XONCD_DBG_ENABLE
/**
 * \brief Get index of nearest object.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 344}
 * \req{30180_SWReqSpec_ADSP_Rating, 345}
 *
 * \param[in]  obj_list
 * \return nearest_ind
 */
static u8 FindNearestObjIndex(const struct CASP_gen_dynamic_object_list_S *obj_list)
{
    u8 num_dyn_objects = MTLI_MinU8(obj_list->num_objects, CASP_EMOD_MAX_NUM_OBJECTS);
    u8 i;
    u8 nearest_ind = 0;
    si16 nearest_x_cm = SI16_MAX;
    XONCD_ERRT(num_dyn_objects == obj_list->num_objects, ERRT_HIGH);
    for (i = 0; i < num_dyn_objects; ++i)
    {
        if (nearest_x_cm > obj_list->objects[i].box.pos_with_covar_matrix.x_cm)
        {
            nearest_x_cm = obj_list->objects[i].box.pos_with_covar_matrix.x_cm;
            nearest_ind = i;
        }
        else
        {

        }
    }

    return nearest_ind;
}

/**
* \brief Populate ONCD debug output from the vulnerable road user info
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 497}
*
* \param[in]  stored_vru_infos   persistent info about detected vulnerable road users
* \param[in]  input                     ONCD input
* \param[in]  config                    ONCD configuration
* \param[out] oncd_dbg                  ONCD debug output to be populated
*/
void ONCD_PopulateVruDbgOutput(
    const struct ONCD_vru_infos_S *stored_vru_infos,
    const struct ONCD_input_S *input,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_dbg_data_S *dbg
    )
{
    struct lane_info_S left_lane_info;
    struct lane_info_S right_lane_info;
    f32 bound_y_m;

    left_lane_info.lane = CASP_LI_LEFT;
    left_lane_info.boundary_valid = input->road_model->boundaries[CASP_BOUNDARY_IDX_L].type != CASP_BT_NONE;
    left_lane_info.boundary_poly = &input->road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial;

    right_lane_info.lane = CASP_LI_RIGHT;
    right_lane_info.boundary_valid = input->road_model->boundaries[CASP_BOUNDARY_IDX_R].type != CASP_BT_NONE;
    right_lane_info.boundary_poly = &input->road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial;

    if (TRUE == stored_vru_infos->reported_ego_lane_vru.exists)
    {
        const struct ONCD_vru_info_S* ego_lane_vru =
            &stored_vru_infos->reported_ego_lane_vru;
        dbg->ego_lane.vru_id = ego_lane_vru->id;
        dbg->ego_lane.vru_x_cm = ego_lane_vru->x_pos_cm;
    }
    else
    {
        dbg->ego_lane.vru_id = U8_MAX;
        dbg->ego_lane.vru_x_cm = 0;
    }
    if ((TRUE == stored_vru_infos->reported_right_lane_vru.exists) &&
       (TRUE == right_lane_info.boundary_valid))
    {
        const struct ONCD_vru_info_S* adj_lane_right_vru =
                &stored_vru_infos->reported_right_lane_vru;
        dbg->right_lane.vru_id = adj_lane_right_vru->id;
        dbg->right_lane.vru_x_cm = adj_lane_right_vru->x_pos_cm;
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(right_lane_info.boundary_poly,
                                                  (f32)adj_lane_right_vru->x_pos_cm * MTLI_CM_TO_M_F32);
        dbg->right_lane.vru_pos_bound_y_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
    }
    else
    {
        dbg->right_lane.vru_id = U8_MAX;
        dbg->right_lane.vru_x_cm = 0;
        dbg->right_lane.vru_pos_bound_y_cm = 0;
    }
    if ((TRUE == stored_vru_infos->reported_left_lane_vru.exists) &&
        (TRUE == left_lane_info.boundary_valid))
    {
        const struct ONCD_vru_info_S* adj_lane_left_vru =
                &stored_vru_infos->reported_left_lane_vru;
        dbg->left_lane.vru_id = adj_lane_left_vru->id;
        dbg->left_lane.vru_x_cm = adj_lane_left_vru->x_pos_cm;
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(left_lane_info.boundary_poly,
                                                  (f32)adj_lane_left_vru->x_pos_cm * MTLI_CM_TO_M_F32);
        dbg->left_lane.vru_pos_bound_y_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
    }
    else
    {
        dbg->left_lane.vru_id = U8_MAX;
        dbg->left_lane.vru_x_cm = 0;
        dbg->left_lane.vru_pos_bound_y_cm = 0;
    }
    dbg->right_lane.vru_zone_x_min_cm = full_config->calibration->vru_zone_x_min_cm;
    dbg->right_lane.vru_zone_x_max_cm = full_config->calibration->vru_zone_x_max_cm;
    dbg->right_lane.vru_zone_width_near_cm = full_config->calibration->vru_zone_width_near_cm;
    dbg->right_lane.vru_zone_width_far_cm = full_config->calibration->vru_zone_width_far_cm;
    dbg->right_lane.vru_zone_offset_near_cm = full_config->calibration->vru_zone_offset_near_cm;
    dbg->right_lane.vru_zone_offset_far_cm = full_config->calibration->vru_zone_offset_far_cm;
    dbg->left_lane.vru_zone_x_min_cm = full_config->calibration->vru_zone_x_min_cm;
    dbg->left_lane.vru_zone_x_max_cm = full_config->calibration->vru_zone_x_max_cm;
    dbg->left_lane.vru_zone_width_near_cm = full_config->calibration->vru_zone_width_near_cm;
    dbg->left_lane.vru_zone_width_far_cm = full_config->calibration->vru_zone_width_far_cm;
    dbg->left_lane.vru_zone_offset_near_cm = full_config->calibration->vru_zone_offset_near_cm;
    dbg->left_lane.vru_zone_offset_far_cm = full_config->calibration->vru_zone_offset_far_cm;

    if(TRUE == left_lane_info.boundary_valid)
    {
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(left_lane_info.boundary_poly,
            (f32)full_config->calibration->vru_zone_x_min_cm * MTLI_CM_TO_M_F32);
        dbg->left_lane.bound_y_near_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(left_lane_info.boundary_poly,
            (f32)full_config->calibration->vru_zone_x_max_cm * MTLI_CM_TO_M_F32);
        dbg->left_lane.bound_y_far_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
    }
    if(TRUE == right_lane_info.boundary_valid)
    {
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(right_lane_info.boundary_poly,
            (f32)full_config->calibration->vru_zone_x_min_cm * MTLI_CM_TO_M_F32);
        dbg->right_lane.bound_y_near_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
        bound_y_m = ONCD_EvaluateLaneBoundaryPoly(right_lane_info.boundary_poly,
            (f32)full_config->calibration->vru_zone_x_max_cm * MTLI_CM_TO_M_F32);
        dbg->right_lane.bound_y_far_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
    }
    if (input->dynamic_object_list->num_objects > 0U)
    {
        struct CASP_dynamic_object_S obj;
        enum CASP_lane_id_E obj_lane_id;
        u8 nearest_obj_ind = FindNearestObjIndex(input->dynamic_object_list);
        obj = input->dynamic_object_list->objects[nearest_obj_ind];

        if ((CASP_LI_LEFT == input->dyn_obj_enrichment_list->object_enrichment[nearest_obj_ind].lane_assignment) &&
                (TRUE == left_lane_info.boundary_valid))
        {
            obj_lane_id = FindObjLaneId(&obj, input->road_model,
                &input->dyn_obj_enrichment_list->object_enrichment[nearest_obj_ind],
                full_config);
            dbg->left_lane.nearest_not_relev_reason = (u8)CheckObjectRelevancy(input->host_state_gen, &obj,
                full_config, obj_lane_id, &left_lane_info, &right_lane_info);
            if (dbg->left_lane.vru_pos_bound_y_cm == 0)
            {
                /*populate lane bound pos at the x of the nearest object, if none is selected */
                bound_y_m = ONCD_EvaluateLaneBoundaryPoly(left_lane_info.boundary_poly,
                    (f32)obj.box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);
                dbg->left_lane.vru_pos_bound_y_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
            }
        }
        if ((CASP_LI_RIGHT == input->dyn_obj_enrichment_list->object_enrichment[nearest_obj_ind].lane_assignment) &&
                (TRUE == right_lane_info.boundary_valid))
        {
            obj_lane_id = FindObjLaneId(&obj, input->road_model,
                &input->dyn_obj_enrichment_list->object_enrichment[nearest_obj_ind],
                full_config);
            dbg->right_lane.nearest_not_relev_reason = (u8)CheckObjectRelevancy(input->host_state_gen, &obj,
                full_config, obj_lane_id, &left_lane_info, &right_lane_info);
            if (dbg->right_lane.vru_pos_bound_y_cm == 0)
            {
                /*populate lane bound pos at the x of the nearest object, if none is selected */
                bound_y_m = ONCD_EvaluateLaneBoundaryPoly(left_lane_info.boundary_poly,
                    (f32)obj.box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);
                dbg->right_lane.vru_pos_bound_y_cm = MTLI_ConvRoundF32ToSi16(bound_y_m * MTLI_M_TO_CM_F32);
            }
        }
    }
}
#endif /* XONCD_DBG_ENABLE */



/**
 * \}
 */
