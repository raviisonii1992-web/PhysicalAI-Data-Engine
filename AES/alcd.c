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
 * \file alcd.c
 * \ingroup ALCD
 * \brief Adjacent Lane Collision Detection
 *
 * Architect: Dominik Lenk
 * Owner: Zelin Yang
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
#include "alcd.h"
#ifdef XALCD_DBG_ENABLE
#    include "alcd_dbg.h"
#endif /* XALCD_DBG_ENABLE */

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "casp_gen.h"
#include "casp_trf.h"
#include "mtli.h"
#include "mtlisiconv.h"
#include "gl2d.h"
#include "gl2dfloat.h"



/**
 * \addtogroup ALCD
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/*The tolerance max time differential threshold*/
#define MAX_TIME_DIFF_US            (1000000U)
#define EGO                         (0U)
#define LEFT                        (1U)
#define RIGHT                       (2U)
/* Enable object lane assignment from oben module */
#define ENABLE_OBEN_LANE_ASSIGN     (1)
#define ALCD_UNUSE_MACRO            (0)
/* The valid lateral ttc threshold */
#define LAT_TTC_THRESHOLD_MS        (2000U)
/* The valid lateral dtc threshold */
#define LAT_DTC_THRESHOLD_CM        (1000)
/* Enable lateral condition for rear collision object detection */
#define ENABLE_LATERAL_CONDITION    (0)
/* minimum existance probability */
#define MINIMUM_EXISTENCE_PROB_PCT  (50U)

/* minimum length of a valid interspace */
#define MIN_INTERSPACE_LENGTH_CM  (400)

/* Indizes used for box points and related arrays */
#define PT_FL (0U)  /* front left */
#define PT_FR (1U)  /* front right */
#define PT_RL (2U)  /* rear left */
#define PT_RR (3U)  /* rear right */
#define PT_NUM (4U) /* number of points for arry sizes */

/* conversion */
#define S_TO_MS (1000)
/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

struct ALCD_obj_S
{
    si16 pox_cm;
    si16 poy_cm;
    u16 ttc_ms;
    enum CASP_classification_E class;
    u8 id;
};

/**
 * \brief The indices of the relevant objects per location, U8_MAX if no object present
 */
struct relevant_obj_index_S
{
    u8 front_left;
    u8 front_right;
    u8 side_left;
    u8 side_right;
    u8 rear_left;
    u8 rear_right;
    u8 front_ego;
    u8 rear_ego;
};

/**
 * \brief The closest distances of the relevant objects per location
 */
struct closest_obj_dist_S
{
    si16 front_left;
    si16 front_right;
    si16 side_left;
    si16 side_right;
    si16 rear_left;
    si16 rear_right;
    si16 front_ego;
    si16 rear_ego;
};

/**
 * \brief object data needed multiple times
 */
struct object_data_S
{
    /**
     * rear center point of the object
     */
    struct GL2D_point_S rear_center_cm;
    /**
     * distance of front bumper of object to rear center of ego vehicle
     */
    si16 front_bumper_to_rear_center_cm;
    /**
     * lane assignment of the object
     */
    enum CASP_lane_id_E lane_assignment;
    /**
     * flag indicating if object shall be considered as truck
     */
    bool_T is_truck;
    /**
     * flag inidcating if object shall be considered
     */
    bool_T is_valid_object;
    /**
     * flag inidcating if object is oncoming
     */
    bool_T is_oncoming;
};

/**
 * \brief list of all object data needed multiple times
 */
struct all_object_data_S
{
    struct object_data_S obj[CASP_EMOD_MAX_NUM_OBJECTS];
};

/**
 * \brief Struct include the coordinate of four points which are from four corners of target vehicle
 *
 */
struct box_corner_S
{
    struct GL2D_point_S points_cm[PT_NUM];
};

/**
 * \brief lane position of a corner point
 */
struct lane_position_y_S
{
    si16 left;
    si16 left_left;
    si16 right;
    si16 right_right;
};

/**
 * \brief lane positions of all corner points
 */
struct lane_positions_y_S
{
    struct lane_position_y_S point_cm[PT_NUM];
};

/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct ALCD_data_S
{
    /**
     * worker configuration
     */
    struct ALCD_cfg_S config;
    /**
     * variant configuration pointer
     */
    const struct CASP_variant_cfg_S *p_variant_config;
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
     * flag indicating that startup is complete
     */
    bool_T is_startup_complete;
};


/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct ALCD_data_S g_alcd ;
#ifdef XALCD_DBG_ENABLE
struct ALCD_dbg_data_S g_alcd_debug = { 0 };
#endif


/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

INLINE static bool_T IsTrue(u8 val);
static void GetDefaultConfig(struct ALCD_cfg_S *p_config);
static void SetOutputInvalid(const struct ALCD_output_S *p_output);
static void CalculateObjectData(const struct ALCD_input_S *p_input,
                                struct all_object_data_S *p_all_object_data);
static void ComputeCornerPoint(const struct CASP_dynamic_object_S *p_object,
                               const struct GL2D_point_S *p_rear_center_pos,
                               const struct GL2D_trig_S *p_trig,
                               struct box_corner_S *p_boxcorner);
static void ComputeRearCenterPoint(const struct CASP_dynamic_object_S *p_object,
                                   const struct GL2D_trig_S *p_trig,
                                   struct GL2D_point_S *p_rear_center_point);

static void DetermineInterspaces(const struct CASP_gen_dynamic_object_list_S *p_dyn_obj_list,
                                 const struct all_object_data_S *p_all_object_data,
                                 struct CASP_lane_objects_info_S* p_lane_obj_info);

static void GetClosestObjIndex(const struct all_object_data_S *p_all_object_data,
                               struct relevant_obj_index_S* p_relevant_obj_index,
                               struct relevant_obj_index_S *p_relevant_shil_index);
static bool_T IsTruck(u8 obj_index,const struct ALCD_input_S *p_input);
static bool_T IsValidObject(u8 obj_index, const struct ALCD_input_S *p_input);
static void PrepareLaneChangeOutput(const struct relevant_obj_index_S *p_relevant_object_index,
                                    const struct all_object_data_S *p_all_object_data,
                                    const struct ALCD_input_S *p_input,
                                    const struct ALCD_output_S *p_output);
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
static void ComputeLateralCondition(const struct CASP_dynamic_object_S *p_object,
                                    const struct GL2D_point_S *p_rear_center_cm,
                                    u8 side,
                                    u16* p_lat_ttc_ms,
                                    si16* p_lat_dtc_cm);
#endif
static bool_T RearObjectProcess(u8 index,
                                const struct ALCD_input_S *p_input,
                                const struct all_object_data_S *p_all_object_data,
                                struct ALCD_obj_S *p_obj_info,
                                si16 *p_critical_dist_cm,
                                bool_T is_ego
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
                                ,u8 side
#endif
                                );
static bool_T SideObjectProcess(u8 index,
                                const struct ALCD_input_S *p_input,
                                const struct all_object_data_S *p_all_object_data,
                                struct ALCD_obj_S *p_obj_info);
static bool_T FrontObjectProcess(u8 index,
                                 const struct ALCD_input_S *p_input,
                                 const struct all_object_data_S *p_all_object_data,
                                 struct ALCD_obj_S *p_obj_info);
static void PrepareShiftInLaneOutput(const struct relevant_obj_index_S *p_relevant_shil_index,
                                     const struct all_object_data_S *p_all_object_data,
                                     const struct ALCD_input_S *p_input,
                                     const struct ALCD_output_S *p_output);
static bool_T CalculateFrontShilFlag(u8 index,
                                     const struct all_object_data_S *p_all_object_data,
                                     const struct ALCD_input_S *p_input);
static bool_T CalculateSideShilFlag(u8 index);
static bool_T CalculateRearShilFlag(u8 index,
                                    const struct all_object_data_S *p_all_object_data);
static void PrepareAdjLaneObjInfoOutput(const u32 timestamp_us,
                                        const struct ALCD_output_S *p_output);
static u16 ComputeTTC(si16 dist_cm,
                      si16 rel_v_cmps);
static si16 ComputeFrontCenter2RearBumper(const struct CASP_dynamic_object_S *p_object,
                                          const struct GL2D_trig_S *p_trig,
                                          si16 rear_x_cm);
static si16 GetRelevantLanePosY(const struct CASP_road_model_S *p_road_model,
                                si8 lane_position,
                                si16 x_position_cm);
static void GetLanePositionsY(const struct CASP_road_model_S *p_road_model,
                             const struct box_corner_S *p_boxcorner,
                             struct lane_positions_y_S *p_lane_positions_y);
static bool_T IsLaneAssignValid(const struct box_corner_S *p_boxcorner,
                                const struct lane_positions_y_S *p_lane_positions_y,
                                enum CASP_lane_id_E laneassign);
static bool_T CheckInputs(const struct ALCD_input_S * const p_input);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

INLINE static bool_T IsTrue(u8 val)
{
    return (0U != val);
}

/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultConfig(struct ALCD_cfg_S *p_config)
{
    struct ALCD_cfg_S temp_cfg = ALCD_CFG_S_DEF;
    *p_config = temp_cfg;
}

/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 */
static void SetOutputInvalid(const struct ALCD_output_S *p_output)
{
    if(NULL != p_output->adj_lane_obj_info)
    {
        p_output->adj_lane_obj_info->valid = FALSE;
    }
}

/**
 * \brief calculates the object data for relevant objects
 * \param[in] p_input: The worker input
 * \param[out] p_all_object_data: object data for all objects
 */
static void CalculateObjectData(const struct ALCD_input_S *p_input,
                                struct all_object_data_S *p_all_object_data)
{
    for (u8 object_index = 0U; object_index < (u8)CASP_EMOD_MAX_NUM_OBJECTS; object_index++)
    {
        p_all_object_data->obj[object_index].is_truck = IsTruck(object_index, p_input);
        p_all_object_data->obj[object_index].is_valid_object = IsValidObject(object_index, p_input);
        p_all_object_data->obj[object_index].is_oncoming = p_input->dyn_obj_enrichment_list->object_enrichment[object_index].is_oncoming;

        /* calculate object data only for relevant objects */
        if (   p_all_object_data->obj[object_index].is_valid_object
            || (!IsTrue(g_alcd.config.allow_car_detection_for_shil_flag) && p_all_object_data->obj[object_index].is_truck))
        {
            struct GL2D_trig_S trig;
            const u16 obj_orient_u16f = MTLI_ConvRadToU16((f32)p_input->dynamic_object_list->objects[object_index].box.orientation_mrad * MTLI_MRAD_TO_RAD_F32);

            MTLI_SinCos(obj_orient_u16f, &trig.sin, &trig.cos);

            /* rear center point */
            ComputeRearCenterPoint(&p_input->dynamic_object_list->objects[object_index],
                                   &trig,
                                   &p_all_object_data->obj[object_index].rear_center_cm);

            /* front center to rear bumper */
            p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm =
                    ComputeFrontCenter2RearBumper(&p_input->dynamic_object_list->objects[object_index],
                                                  &trig,
                                                  p_all_object_data->obj[object_index].rear_center_cm.x);

            /* lane assignment */
            p_all_object_data->obj[object_index].lane_assignment = p_input->dyn_obj_enrichment_list->object_enrichment[object_index].lane_assignment;

            /* overrule enrichment data when lane assignment is not set 1 */
             if(CASP_LI_UNKNOWN == p_all_object_data->obj[object_index].lane_assignment)
            {
                 if ((CASP_LI_RIGHT == p_input->dyn_obj_enrichment_list->object_enrichment[object_index].ego_path_assignment) &&
                     ((si16)p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R].detect_end_m < (p_input->dyn_obj_enrichment_list->object_enrichment[object_index].rear_center_point.x_cm * 100)))
                 {
                     p_all_object_data->obj[object_index].lane_assignment = CASP_LI_RIGHT;
                 }
                 else if ((CASP_LI_LEFT == p_input->dyn_obj_enrichment_list->object_enrichment[object_index].ego_path_assignment) &&
                            ((si16)p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L].detect_end_m < (p_input->dyn_obj_enrichment_list->object_enrichment[object_index].rear_center_point.x_cm * 100)))
                 {
                     p_all_object_data->obj[object_index].lane_assignment = CASP_LI_LEFT;
                 }
                 else
                 {
                     /* nothing to do */
                 }
            }

            /* overrule enrichment data when lane assignment is not set
             * - also we need to re-check the lane assignment if the target is close to host. We do not want to do lane change if target is next to us */
#if defined(ENABLE_OBEN_LANE_ASSIGN) && (ENABLE_OBEN_LANE_ASSIGN == 1)
            if (   (CASP_LI_UNKNOWN == p_all_object_data->obj[object_index].lane_assignment)
                || (   (p_all_object_data->obj[object_index].rear_center_cm.x > -700)
                    && (p_all_object_data->obj[object_index].rear_center_cm.x < 700)))
#endif
            {
                struct box_corner_S object_corner_point;
                struct lane_positions_y_S lane_positions_y;

                ComputeCornerPoint(&p_input->dynamic_object_list->objects[object_index],
                                   &p_all_object_data->obj[object_index].rear_center_cm,
                                   &trig,
                                   &object_corner_point);
                GetLanePositionsY(p_input->road_model, &object_corner_point, &lane_positions_y);

                if(TRUE == IsLaneAssignValid(&object_corner_point, &lane_positions_y, CASP_LI_LEFT))
                {
                    p_all_object_data->obj[object_index].lane_assignment = CASP_LI_LEFT;
                }
                else if(TRUE == IsLaneAssignValid(&object_corner_point, &lane_positions_y, CASP_LI_RIGHT))
                {
                    p_all_object_data->obj[object_index].lane_assignment = CASP_LI_RIGHT;
                }
                else if(TRUE == IsLaneAssignValid(&object_corner_point, &lane_positions_y, CASP_LI_EGO))
                {
                    p_all_object_data->obj[object_index].lane_assignment = CASP_LI_EGO;
                }
                else
                {
                    /*do nothing*/
                }
            }
        }
    }
}

/**
 * \brief Calculates the output of the worker.
 *
 * If an error occurs the error code is set to CASP_EC_INPUT_INVALID, CASP_EC_CRITICAL or CASP_EC_OUTPUT_INVALID and the
 * status code may change to CASP_SC_ERROR indicating a reset is required.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void CalculateOutput(const struct ALCD_input_S *p_input,
                            const struct ALCD_output_S *p_output)
{
    bool_T is_error = FALSE;
    struct relevant_obj_index_S relevant_obj_index;
    struct relevant_obj_index_S relevant_shil_obj_index;
    struct all_object_data_S all_object_data = { 0 };

    is_error = !CheckInputs(p_input);
    PrepareAdjLaneObjInfoOutput(p_input->road_model->timestamp_us, p_output);

    if (!is_error)
    {
        CalculateObjectData(p_input, &all_object_data);
        GetClosestObjIndex(&all_object_data, &relevant_obj_index, &relevant_shil_obj_index);
        PrepareLaneChangeOutput(&relevant_obj_index, &all_object_data, p_input, p_output);
        PrepareShiftInLaneOutput(&relevant_shil_obj_index, &all_object_data, p_input, p_output);
        DetermineInterspaces(p_input->dynamic_object_list, &all_object_data, p_output->lane_obj_info);
    }

    /* error handling */
    if (!is_error)
    {
        p_output->adj_lane_obj_info->valid = TRUE;
        p_output->lane_obj_info->valid = TRUE;
    }
    else
    {
        /* nothing to be done in case of error */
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
static void Process(const struct ALCD_input_S *p_input,
                    const struct ALCD_output_S *p_output)
{
    /* check all non feedback inputs */
    if (   (NULL != p_input->dyn_obj_enrichment_list)
        && (NULL != p_input->dynamic_object_list)
        && (NULL != p_input->ego_path_gen)
        && ((NULL != p_input->host_state_gen) || !g_alcd.is_startup_complete)
        && (NULL != p_input->road_model))
    {
        if (NULL == p_input->host_state_gen)
        {
            g_alcd.error = CASP_EC_OUTPUT_INVALID;
            p_output->adj_lane_obj_info->valid = FALSE;
        }
        else
        {
            g_alcd.is_startup_complete = TRUE;
            CalculateOutput(p_input, p_output);
        }
    }
    else
    {
        g_alcd.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of ALCD_Update() */

        XALCD_ERRT(NULL != p_input->dyn_obj_enrichment_list, ERRT_HIGH);
        XALCD_ERRT(NULL != p_input->dynamic_object_list, ERRT_HIGH);
        XALCD_ERRT(NULL != p_input->ego_path_gen, ERRT_HIGH);
        XALCD_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XALCD_ERRT(NULL != p_input->road_model, ERRT_HIGH);
    }
}

/**
 * \brief Compute the coordinates of all corners of the target vehicle.
 *
 * \param[in] p_object: Object parameter from OBJD.
 * \param[in] p_rear_center_pos: rear center point of the object
 * \param[out] p_boxcorner: Struct include the coordinate of four points which are from four coneres of target vehicle.
 */
static void ComputeCornerPoint(const struct CASP_dynamic_object_S *p_object,
                               const struct GL2D_point_S *p_rear_center_pos,
                               const struct GL2D_trig_S *p_trig,
                               struct box_corner_S *p_boxcorner)
{
    const u16 half_obj_width_cm = p_object->box.width_cm / 2U;
    bool_T is_error;

    /* If an error is triggered, then the algorithm needs to be adapted. Currently it is not expected to happen as the
       detection range is less than SI16_MAX cm. */

    /* front */
    p_boxcorner->points_cm[PT_FL] = *p_rear_center_pos;
    is_error = GL2D_MovePt(&p_boxcorner->points_cm[PT_FL], (si16)p_object->box.length_cm, p_trig->cos, p_trig->sin);
    XALCD_ERRT(is_error, ERRT_ASSERT);
    p_boxcorner->points_cm[PT_FR] = p_boxcorner->points_cm[PT_FL];

    /* left */
    is_error = GL2D_MovePt(&p_boxcorner->points_cm[PT_FL], (si16)half_obj_width_cm, p_trig->sin, p_trig->cos);
    XALCD_ERRT(is_error, ERRT_ASSERT);
    p_boxcorner->points_cm[PT_RL] = *p_rear_center_pos;
    is_error = GL2D_MovePt(&p_boxcorner->points_cm[PT_RL], (si16)half_obj_width_cm, p_trig->sin, p_trig->cos);
    XALCD_ERRT(is_error, ERRT_ASSERT);

    /* right */
    is_error = GL2D_MovePt(&p_boxcorner->points_cm[PT_FR], -(si16)half_obj_width_cm, p_trig->sin, p_trig->cos);
    XALCD_ERRT(is_error, ERRT_ASSERT);
    p_boxcorner->points_cm[PT_RR] = *p_rear_center_pos;
    is_error = GL2D_MovePt(&p_boxcorner->points_cm[PT_RR], -(si16)half_obj_width_cm, p_trig->sin, p_trig->cos);
    XALCD_ERRT(is_error, ERRT_ASSERT);
}

/**
 * \brief Calculate the rear center point of the object
 * \param[in] p_object: The object data from OBJD
 * \param[out] p_rear_center_point: the rear center point
 */
static void ComputeRearCenterPoint(const struct CASP_dynamic_object_S *p_object,
                                   const struct GL2D_trig_S *p_trig,
                                   struct GL2D_point_S *p_rear_center_point)
{
    struct GL2D_point32_S pt;
    bool_T ok;

    pt.x = (si32)p_object->box.pos_with_covar_matrix.x_cm;
    pt.y = (si32)p_object->box.pos_with_covar_matrix.y_cm;

    /* calculate point in si32 to avoid overflow */
    switch (p_object->box.reference_point_type)
    {
    case CASP_RPT_FRONT_LEFT_CORNER:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_FRONT_RIGHT_CORNER:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        ok = GL2D_MovePt32(&pt, (si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_REAR_LEFT_CORNER:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_REAR_RIGHT_CORNER:
        ok = GL2D_MovePt32(&pt, (si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_CENTER_OF_FRONT_EDGE:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_CENTER_OF_LEFT_EDGE:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm / 2, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_CENTER_OF_RIGHT_EDGE:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        ok = GL2D_MovePt32(&pt, (si32)p_object->box.width_cm / 2, p_trig->sin, p_trig->cos);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_BOX_CENTER:
        ok = GL2D_MovePt32(&pt, -(si32)p_object->box.length_cm / 2, p_trig->cos, p_trig->sin);
        XALCD_ERRT(ok, ERRT_ASSERT);
        break;

    case CASP_RPT_CENTER_OF_REAR_EDGE:
    default:
        XALCD_ERRT(CASP_RPT_CENTER_OF_REAR_EDGE == p_object->box.reference_point_type, ERRT_HIGH);
        /* nothing else to do */
        break;
    }

    /* saturate the result to si16 */
    p_rear_center_point->x = (si16)MTLI_LimSi32(pt.x, SI16_MIN, SI16_MAX);
    p_rear_center_point->y = (si16)MTLI_LimSi32(pt.y, SI16_MIN, SI16_MAX);
}

/**
 * \brief Initializes the closest object structures
 *
 * \param p_relevant_obj_index: list of indices for all objects
 * \param p_relevant_shil_index: list of indices for shil relevant objects
 * \param p_all_obj_dist: list of distances for all objects
 * \param p_shil_obj_dist: list of distances for shil relevant objects
 */
static void InitObjStructs(struct relevant_obj_index_S *p_relevant_obj_index,
                           struct relevant_obj_index_S *p_relevant_shil_index,
                           struct closest_obj_dist_S *p_all_obj_dist,
                           struct closest_obj_dist_S *p_shil_obj_dist)
{
    p_relevant_obj_index->front_left = U8_MAX;
    p_relevant_obj_index->front_right = U8_MAX;
    p_relevant_obj_index->side_left = U8_MAX;
    p_relevant_obj_index->side_right = U8_MAX;
    p_relevant_obj_index->rear_left = U8_MAX;
    p_relevant_obj_index->rear_right = U8_MAX;
    p_relevant_obj_index->front_ego = U8_MAX;
    p_relevant_obj_index->rear_ego = U8_MAX;

    p_all_obj_dist->front_left = SI16_MAX;
    p_all_obj_dist->front_right = SI16_MAX;
    p_all_obj_dist->side_left = SI16_MAX;
    p_all_obj_dist->side_right = SI16_MAX;
    p_all_obj_dist->rear_left = SI16_MIN;
    p_all_obj_dist->rear_right = SI16_MIN;
    p_all_obj_dist->front_ego = SI16_MAX;
    p_all_obj_dist->rear_ego = SI16_MIN;

    /* copy the initialization if there are no cars allowed for shil, otherwise it is not used */
    if (!IsTrue(g_alcd.config.allow_car_detection_for_shil_flag))
    {
        *p_shil_obj_dist = *p_all_obj_dist;
        *p_relevant_shil_index = *p_relevant_obj_index;
    }
}


/**
 * \brief: Sort object index into list - increasing based x position
 *
 * \param[in] p_all_object_data: list of distances for all objects
 * \param[in] new_idx: index of new object
 * \param[inout] p_num: number of current existing object inside the sort array
 * \param[inout] sort_array: array of sorted object indexes
 */
static void IncObjIdxSort(const struct all_object_data_S *p_all_object_data, u8 new_idx, u8* p_num, u8 sort_array[])
{
    u8 idx;
    u8 tmp_idx;

    /* add new object to the end of the sort list*/
    sort_array[*p_num] = new_idx;
    *p_num = *p_num + 1U;
    /* switch with previous obj till the position is in increasing order */
    for (idx = *p_num - 1U; idx > 0U; idx--)
    {
        if (p_all_object_data->obj[sort_array[idx]].rear_center_cm.x < p_all_object_data->obj[sort_array[idx-1U]].rear_center_cm.x)
        {
            tmp_idx = sort_array[idx];
            sort_array[idx] = sort_array[idx-1U];
            sort_array[idx-1U] = tmp_idx;
        }
        else
        {
            break;
        }
    }
}


/**
 * \brief: Process object list information for one lane
 *
 * \param[in] p_dyn_obj_list: fused dynamic object data
 * \param[in] p_all_object_data: ALCD preprocessed dynamic object data
 * \param[in] obj_idx: object index of all object list
 * \param[in] lane_obj_idx: index of object list of the relevant lane
 * \param[out] lane_obj_info: determined lane object list
 * \param[inout] p_closest_idx: index of closest object
 */
static void FillLaneObjSortList(const struct CASP_gen_dynamic_object_list_S *p_dyn_obj_list,
                                const struct all_object_data_S *p_all_object_data,
                                u8 obj_idx, u8 lane_obj_idx,
                                struct CASP_lane_object_info_S lane_obj[],
                                u8* p_closest_idx)
{
    if((obj_idx < (u8)CASP_EMOD_MAX_NUM_OBJECTS) && (lane_obj_idx < CASP_NUM_MAX_LANE_OBJ))
    {
        const si16 rear_axle_to_front_cm = (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm + (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm;
        /* const si16 rear_axle_to_rear_cm = rear_axle_to_front_cm - (si16)g_alcd.p_variant_config->veh_dimensions.vehicle_length_cm; */

        lane_obj[lane_obj_idx].classification = p_dyn_obj_list->objects[obj_idx].classification_info.classification;
        lane_obj[lane_obj_idx].id = p_dyn_obj_list->objects[obj_idx].track.id;
        lane_obj[lane_obj_idx].long_speed_cmps = p_dyn_obj_list->objects[obj_idx].vel_with_covar_matrix.abs_x_cmps;
        lane_obj[lane_obj_idx].long_acc_cmps2 = p_dyn_obj_list->objects[obj_idx].accel_with_covar_matrix.x_cmps2;
        lane_obj[lane_obj_idx].dist_ego_front_to_trgt_rear_cm = p_all_object_data->obj[obj_idx].rear_center_cm.x - rear_axle_to_front_cm;
        /* p_all_object_data->obj[obj_idx].front_bumper_to_rear_center_cm - rear_axle_to_front_cm; */
        lane_obj[lane_obj_idx].dist_ego_rear_to_trgt_front_cm = p_all_object_data->obj[obj_idx].front_bumper_to_rear_center_cm;
        /* p_all_object_data->obj[obj_idx].rear_center_cm.x + rear_axle_to_rear_cm; */

        if ((lane_obj[lane_obj_idx].dist_ego_front_to_trgt_rear_cm > 0) && (U8_MAX == *p_closest_idx))
        {
            *p_closest_idx = lane_obj_idx;
        }
    }
    /*set last value to invalid*/
    if((obj_idx + 1U) < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        lane_obj[lane_obj_idx+1U].id = U8_MAX;
    }
}

/**
 * \brief: Determine interspaces for ego and adjacent lanes

 * \param[in] p_dyn_obj_list: fused dynamic object data
 * \param[in] p_all_object_data: ALCD preprocessed dynamic object data
 * \param[out] p_lane_obj_info: lane object info
 */
static void DetermineInterspaces(const struct CASP_gen_dynamic_object_list_S *p_dyn_obj_list,
                                 const struct all_object_data_S *p_all_object_data,
                                 struct CASP_lane_objects_info_S* p_lane_obj_info)
{
    u8 sort_idx_left[CASP_EMOD_MAX_NUM_OBJECTS];
    u8 sort_idx_right[CASP_EMOD_MAX_NUM_OBJECTS];
    u8 sort_idx_ego[CASP_EMOD_MAX_NUM_OBJECTS];
    u8 idx;
    p_lane_obj_info->num_adj_left = 0U;
    p_lane_obj_info->num_adj_right = 0U;
    p_lane_obj_info->num_ego = 0U;

    /* determine sorted order of object per lanes*/
    for (idx = 0U; idx < (u8)CASP_EMOD_MAX_NUM_OBJECTS; idx++)
    {
        switch (p_all_object_data->obj[idx].lane_assignment)
        {
            case CASP_LI_LEFT:
                IncObjIdxSort(p_all_object_data, idx, &p_lane_obj_info->num_adj_left, sort_idx_left);
                break;
            case CASP_LI_RIGHT:
                IncObjIdxSort(p_all_object_data, idx, &p_lane_obj_info->num_adj_right, sort_idx_right);
                break;
            case CASP_LI_EGO:
                IncObjIdxSort(p_all_object_data, idx, &p_lane_obj_info->num_ego, sort_idx_ego);
                break;
            default:
                /* do nothing */
            break;
        }
    }

    /* fill interspaces  - left */
    p_lane_obj_info->adj_left_first_front_obj_idx = U8_MAX;
    (void)memset(&p_lane_obj_info->adj_left, 0, sizeof(p_lane_obj_info->adj_left));
    p_lane_obj_info->adj_left[0].id = U8_MAX;
    for (idx = 0U; idx < p_lane_obj_info->num_adj_left; idx++)
    {
        FillLaneObjSortList(p_dyn_obj_list, p_all_object_data, sort_idx_left[idx], idx, p_lane_obj_info->adj_left, &p_lane_obj_info->adj_left_first_front_obj_idx);
    }

    /* fill interspaces  - right */
    p_lane_obj_info->adj_right_first_front_obj_idx = U8_MAX;
    (void)memset(&p_lane_obj_info->adj_right, 0, sizeof(p_lane_obj_info->adj_right));
    p_lane_obj_info->adj_right[0].id = U8_MAX;
    for (idx = 0U; idx < p_lane_obj_info->num_adj_right; idx++)
    {
        FillLaneObjSortList(p_dyn_obj_list, p_all_object_data, sort_idx_right[idx], idx, p_lane_obj_info->adj_right, &p_lane_obj_info->adj_right_first_front_obj_idx);
    }

    /* fill interspaces  - ego */
    p_lane_obj_info->ego_first_front_obj_idx = U8_MAX;
    (void)memset(&p_lane_obj_info->ego, 0, sizeof(p_lane_obj_info->ego));
    p_lane_obj_info->ego[0].id = U8_MAX;
    for (idx = 0U; idx < p_lane_obj_info->num_ego; idx++)
    {
        FillLaneObjSortList(p_dyn_obj_list, p_all_object_data, sort_idx_ego[idx], idx, p_lane_obj_info->ego, &p_lane_obj_info->ego_first_front_obj_idx);
    }
}

/**
 * \brief Get the index of closest objects.(object type can be car/truck/motorcycle)
 *
 * Get the closest object in adjacent lane including front-left, front-right,
 * rear-left, rear-right, blind-spot-left, blind-spot-right.
 *
 * \param[in] p_all_object_data: the object data
 * \param[in] is_for_truck: Check the which object class need.
 * \param[out] p_relevant_obj_index: The object index struct output
 */
static void GetClosestObjIndex(const struct all_object_data_S *p_all_object_data,
                               struct relevant_obj_index_S *p_relevant_obj_index,
                               struct relevant_obj_index_S *p_relevant_shil_index)
{
    struct closest_obj_dist_S all_obj_dist_x_cm;
    struct closest_obj_dist_S shil_obj_dist_x_cm;
    const si16 central_point_cm = (g_alcd.config.threshold_x_front_dist_cm + g_alcd.config.threshold_x_rear_dist_cm) / 2;
    bool_T is_truck_for_shil = !IsTrue(g_alcd.config.allow_car_detection_for_shil_flag);

    InitObjStructs(p_relevant_obj_index, p_relevant_shil_index,
                   &all_obj_dist_x_cm, &shil_obj_dist_x_cm);

    for (u8 object_index = 0U; object_index < (u8)CASP_EMOD_MAX_NUM_OBJECTS; object_index++)
    {
        bool_T do_obj = p_all_object_data->obj[object_index].is_valid_object;
        bool_T do_shil = (is_truck_for_shil && p_all_object_data->obj[object_index].is_truck);
        bool_T do_oncoming = p_all_object_data->obj[object_index].is_oncoming;

        /* process only relevant objects */
        if ((do_obj || do_shil) && (!do_oncoming))
        {
            switch (p_all_object_data->obj[object_index].lane_assignment)
            {
            case CASP_LI_LEFT:
                if (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm < g_alcd.config.threshold_x_rear_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > all_obj_dist_x_cm.rear_left))
                    {
                        all_obj_dist_x_cm.rear_left = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_obj_index->rear_left = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > shil_obj_dist_x_cm.rear_left))
                    {
                        shil_obj_dist_x_cm.rear_left = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_shil_index->rear_left = object_index;
                    }
                }
                else if (p_all_object_data->obj[object_index].rear_center_cm.x > g_alcd.config.threshold_x_front_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].rear_center_cm.x < all_obj_dist_x_cm.front_left))
                    {
                        all_obj_dist_x_cm.front_left = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_obj_index->front_left = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].rear_center_cm.x < shil_obj_dist_x_cm.front_left))
                    {
                        shil_obj_dist_x_cm.front_left = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_shil_index->front_left = object_index;
                    }
                }
                else
                {
                    const si16 object_pos_corrected_cm = MTLI_AbsSatSi16(p_all_object_data->obj[object_index].rear_center_cm.x - central_point_cm);
                    if (do_obj && (object_pos_corrected_cm < all_obj_dist_x_cm.side_left))
                    {
                        all_obj_dist_x_cm.side_left = object_pos_corrected_cm;
                        p_relevant_obj_index->side_left = object_index;
                    }
                    if (do_shil && (object_pos_corrected_cm < shil_obj_dist_x_cm.side_left))
                    {
                        shil_obj_dist_x_cm.side_left = object_pos_corrected_cm;
                        p_relevant_shil_index->side_left = object_index;
                    }
                }
                break;

            case CASP_LI_RIGHT:
                if (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm < g_alcd.config.threshold_x_rear_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > all_obj_dist_x_cm.rear_right))
                    {
                        all_obj_dist_x_cm.rear_right = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_obj_index->rear_right = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > shil_obj_dist_x_cm.rear_right))
                    {
                        shil_obj_dist_x_cm.rear_right = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_shil_index->rear_right = object_index;
                    }
                }
                else if (p_all_object_data->obj[object_index].rear_center_cm.x > g_alcd.config.threshold_x_front_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].rear_center_cm.x < all_obj_dist_x_cm.front_right))
                    {
                        all_obj_dist_x_cm.front_right = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_obj_index->front_right = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].rear_center_cm.x < shil_obj_dist_x_cm.front_right))
                    {
                        shil_obj_dist_x_cm.front_right = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_shil_index->front_right = object_index;
                    }
                }
                else
                {
                    const si16 object_pos_corrected_cm = MTLI_AbsSatSi16(p_all_object_data->obj[object_index].rear_center_cm.x - central_point_cm);
                    if (do_obj && (object_pos_corrected_cm < all_obj_dist_x_cm.side_right))
                    {
                        all_obj_dist_x_cm.side_right = object_pos_corrected_cm;
                        p_relevant_obj_index->side_right = object_index;
                    }
                    if (do_shil && (object_pos_corrected_cm < shil_obj_dist_x_cm.side_right))
                    {
                        shil_obj_dist_x_cm.side_right = object_pos_corrected_cm;
                        p_relevant_shil_index->side_right = object_index;
                    }
                }
                break;

            case CASP_LI_EGO:
                if (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm < g_alcd.config.threshold_x_rear_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > all_obj_dist_x_cm.rear_ego))
                    {
                        all_obj_dist_x_cm.rear_ego = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_obj_index->rear_ego = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm > shil_obj_dist_x_cm.rear_ego))
                    {
                        shil_obj_dist_x_cm.rear_ego = p_all_object_data->obj[object_index].front_bumper_to_rear_center_cm;
                        p_relevant_shil_index->rear_ego = object_index;
                    }
                }
                else if (p_all_object_data->obj[object_index].rear_center_cm.x > g_alcd.config.threshold_x_front_dist_cm)
                {
                    if (do_obj && (p_all_object_data->obj[object_index].rear_center_cm.x < all_obj_dist_x_cm.front_ego))
                    {
                        all_obj_dist_x_cm.front_ego = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_obj_index->front_ego = object_index;
                    }
                    if (do_shil && (p_all_object_data->obj[object_index].rear_center_cm.x < shil_obj_dist_x_cm.front_ego))
                    {
                        shil_obj_dist_x_cm.front_ego = p_all_object_data->obj[object_index].rear_center_cm.x;
                        p_relevant_shil_index->front_ego = object_index;
                    }
                }
                else
                {
                    /* nothing */
                }

                break;

            default:
                /* nothing */
                break;
            }
        }
    }

    /* if is_truck_for_shil is FALSE, then cars are allowed and both relevant object index lists are equal  */
    if (!is_truck_for_shil)
    {
        *p_relevant_shil_index = *p_relevant_obj_index;
    }
}

/**
 * \brief Check if the object is a truck.
 * \param obj_index: The object list index
 * \param p_input: The worker input
 * \return Whether the object is a truck or not
 */
static bool_T IsTruck(u8 obj_index,
                      const struct ALCD_input_S *p_input)
{
    bool_T ret;

    if (   (U8_MAX != p_input->dynamic_object_list->objects[obj_index].track.id)
        && (CASP_C_TRUCK == p_input->dynamic_object_list->objects[obj_index].classification_info.classification)
        && (p_input->dynamic_object_list->objects[obj_index].track.existence_prob_pcnt >= MINIMUM_EXISTENCE_PROB_PCT))
    {
        ret = TRUE;
    }
    else
    {
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Check if the object is valid for lane change.
 *
 * \param[in] obj_index: The object list index
 * \param[in] p_input: The worker input
 * \return Whether the object is valid for lane change
 */
static bool_T IsValidObject(u8 obj_index,
                            const struct ALCD_input_S *p_input)
{
    bool_T ret;
    const enum CASP_classification_E object_class = p_input->dynamic_object_list->objects[obj_index].classification_info.classification;

    if(   (U8_MAX != p_input->dynamic_object_list->objects[obj_index].track.id)
       && (   (object_class == CASP_C_MOTORBIKE) || (object_class == CASP_C_CAR) || (object_class == CASP_C_TRUCK)
           || (IsTrue(g_alcd.config.allow_bicycle_detect_ovt_objs) && (object_class == CASP_C_BICYCLE)))
       && (p_input->dynamic_object_list->objects[obj_index].track.existence_prob_pcnt >= MINIMUM_EXISTENCE_PROB_PCT))
    {
        ret = TRUE;
    }
    else
    {
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Prepare output for lane change.
 *
 * Prepare output including object-select-flag, ttc, dtc for lane change function
 *
 * \param[in] p_relevant_object_index: The object index struct output
 * \param[in] p_all_object_data: the object data
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void PrepareLaneChangeOutput(const struct relevant_obj_index_S *p_relevant_object_index,
                                    const struct all_object_data_S *p_all_object_data,
                                    const struct ALCD_input_S *p_input,
                                    const struct ALCD_output_S *p_output)
{
    struct ALCD_obj_S front_obj_l   = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S front_obj_r   = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S front_obj_ego = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S rear_obj_l    = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S rear_obj_r    = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S rear_obj_ego  = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S side_obj_l    = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};
    struct ALCD_obj_S side_obj_r    = {SI16_MAX, SI16_MAX, U16_MAX, CASP_C_UNKNOWN, U8_MAX};

    si16 critical_dist_rear_l_cm = 0, critical_dist_rear_r_cm = 0, critical_dist_rear_ego_cm = 0;
    /*The process of handling ego target*/
    p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.is_obj_present =
            FrontObjectProcess(p_relevant_object_index->front_ego, p_input, p_all_object_data, &front_obj_ego);
    p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.is_obj_present =
            RearObjectProcess(p_relevant_object_index->rear_ego, p_input, p_all_object_data,
                              &rear_obj_ego, &critical_dist_rear_ego_cm, TRUE
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
                              , EGO
#endif
                              );

    /*The process of handling left target*/
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.is_front_obj_present =
            FrontObjectProcess(p_relevant_object_index->front_left, p_input, p_all_object_data, &front_obj_l);
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.is_side_object_present =
            SideObjectProcess(p_relevant_object_index->side_left, p_input, p_all_object_data, &side_obj_l);
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.is_rear_obj_present =
            RearObjectProcess(p_relevant_object_index->rear_left, p_input, p_all_object_data,
                              &rear_obj_l, &critical_dist_rear_l_cm, FALSE
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
                              , LEFT
#endif
                              );
    /*The process of handling right target*/
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.is_front_obj_present =
            FrontObjectProcess(p_relevant_object_index->front_right, p_input, p_all_object_data, &front_obj_r);
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.is_side_object_present =
            SideObjectProcess(p_relevant_object_index->side_right, p_input, p_all_object_data, &side_obj_r);
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.is_rear_obj_present =
            RearObjectProcess(p_relevant_object_index->rear_right, p_input, p_all_object_data,
                              &rear_obj_r, &critical_dist_rear_r_cm, FALSE
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
                              , RIGHT
#endif
                              );

    p_output->adj_lane_obj_info->obj_coll_info_left_lane.side_obj_classification        = side_obj_l.class;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.side_obj_id                    = side_obj_l.id;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.side_obj_classification       = side_obj_r.class;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.side_obj_id                   = side_obj_r.id;

    p_output->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_ttc_ms                = rear_obj_l.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_dtc_cm                = MTLI_AbsSatSi16(rear_obj_l.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.rear_critical_distance_cm      = (u16)critical_dist_rear_l_cm;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_classification        = rear_obj_l.class;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_id                    = rear_obj_l.id;

    p_output->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_ttc_ms               = rear_obj_r.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_dtc_cm               = MTLI_AbsSatSi16(rear_obj_r.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.rear_critical_distance_cm     = (u16)critical_dist_rear_r_cm;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_classification       = rear_obj_r.class;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_id                   = rear_obj_r.id;

    p_output->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_ttc_ms               = front_obj_l.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_dtc_cm               = MTLI_AbsSatSi16(front_obj_l.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_classification       = front_obj_l.class;
    p_output->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_id                   = front_obj_l.id;

    p_output->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_ttc_ms              = front_obj_r.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_dtc_cm              = MTLI_AbsSatSi16(front_obj_r.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_classification      = front_obj_r.class;
    p_output->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_id                  = front_obj_r.id;

    p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.obj_ttc_ms                 = front_obj_ego.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.obj_dtc_cm                 = MTLI_AbsSatSi16(front_obj_ego.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.object_classification      = front_obj_ego.class;
    p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.obj_id                     = front_obj_ego.id;
    if (p_relevant_object_index->front_ego < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        p_output->adj_lane_obj_info->obj_coll_info_front_ego_lane.obj_abs_speed_cmps = p_input->dyn_obj_enrichment_list->object_enrichment[p_relevant_object_index->front_ego].abs_speed_cmps;
    }

    p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.obj_ttc_ms                 = rear_obj_ego.ttc_ms;
    p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.obj_dtc_cm                 = MTLI_AbsSatSi16(rear_obj_ego.pox_cm);
    p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.object_classification      = rear_obj_ego.class;
    p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.obj_id                     = rear_obj_ego.id;
    if (p_relevant_object_index->rear_ego < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        p_output->adj_lane_obj_info->obj_coll_info_rear_ego_lane.obj_abs_speed_cmps = p_input->dyn_obj_enrichment_list->object_enrichment[p_relevant_object_index->rear_ego].abs_speed_cmps;
    }
}

/**
 * \brief Check if the rear object is blocking the lane change.
 *
 * According the equation below to check if the rear object is blocking the lane change.
 * Scritical = (v_rear - v_ego) * tB + (v_rear - v_ego)**2 / (2 * a) + v_ego * tG
 *
 * \param[in] index: The object index
 * \param[in] p_input: The worker input
 * \param[in] p_all_object_data: the object data
 * \param[in] p_obj_info: The object information
 * \param[out] p_critical_dist_cm: the critical distance
 * \param[in] is_ego: Indicate if these output used for ego target
 * \param[in] side: Indicate which side should be sleceted
 * \return Whether the rear object is blocking lane change
 */
static bool_T RearObjectProcess(u8 index,
                                const struct ALCD_input_S *p_input,
                                const struct all_object_data_S *p_all_object_data,
                                struct ALCD_obj_S* p_obj_info,
                                si16 *p_critical_dist_cm,
                                bool_T is_ego
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
                                , u8 side
#endif
                                )
{
    bool_T ret = FALSE;
    f32 v_rear_rel_cmps, v_rear_abs_cmps, s_critical_cm;
    si16 obj_x_cm, host_v_cmps, v_rel_obj_2ttc, dis_tg_cm;
    u16 obj_ttc_ms;
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
    si16 lat_dtc_m;
    u16 lat_ttc_ms;
#endif

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        v_rear_abs_cmps  = (f32)p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps;

        obj_x_cm = p_all_object_data->obj[index].front_bumper_to_rear_center_cm;
        host_v_cmps = MTLI_ConvRoundF32ToSi16(p_input->host_state_gen->velocity_long_mps * MTLI_M_TO_CM_F32);
        v_rel_obj_2ttc = p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps - host_v_cmps;
        obj_ttc_ms = ComputeTTC(obj_x_cm, v_rel_obj_2ttc);

        /*this value only for comparing with s_critical*/
        obj_x_cm = MTLI_AbsSatSi16(obj_x_cm);
        v_rear_abs_cmps = MTLI_MinF32(v_rear_abs_cmps, (130.0F/3.6F) * MTLI_M_TO_CM_F32);
        v_rear_rel_cmps = v_rear_abs_cmps - (f32)host_v_cmps;
        if (v_rear_rel_cmps > 0.0F)
        {
            f32 divisor_cmps2 = (2.0F * ((f32)g_alcd.config.critical_dist_decel_10th_mpss / 10.0F)) * MTLI_M_TO_CM_F32;
            s_critical_cm  = ((v_rear_rel_cmps * (f32)g_alcd.config.critical_dist_driver_reaction_time_ms * MTLI_MSEC_TO_SEC_F32)
                                + ((v_rear_rel_cmps*v_rear_rel_cmps)/divisor_cmps2))
                                + ((f32)host_v_cmps * (f32)g_alcd.config.critical_dist_final_time_gap_ms * MTLI_MSEC_TO_SEC_F32);
        }
        else
        {
            s_critical_cm = 0.0F;
        }
        dis_tg_cm = MTLI_MulDivSatSi16(host_v_cmps, g_alcd.config.to_be_collis_timeGap_base_ms, S_TO_MS);
        *p_critical_dist_cm = MTLI_ConvRoundF32ToSi16(MTLI_MaxF32(s_critical_cm, (f32)dis_tg_cm));

        /*Output the ttc and dtc if there is a valid object*/
        p_obj_info->ttc_ms = obj_ttc_ms;
        p_obj_info->pox_cm = -obj_x_cm;
        p_obj_info->poy_cm = p_all_object_data->obj[index].rear_center_cm.y;
        p_obj_info->class  = p_input->dynamic_object_list->objects[index].classification_info.classification;
        p_obj_info->id     = (u8)p_input->dynamic_object_list->objects[index].track.id;
        if (FALSE == is_ego)
        {
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
            ComputeLateralCondition(&p_input->dynamic_object_list->objects[index], &p_all_object_data->obj[index].rear_center_cm, side, &lat_ttc_ms, &lat_dtc_m);
#endif
            if(   ((obj_x_cm < g_alcd.config.elk_overtaking_dtc_cm) || (obj_ttc_ms < g_alcd.config.elk_overtaking_ttc_ms))
               && (   (p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps >= (si16)g_alcd.config.elk_target_min_abs_vel_cmps)
                   && (p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps <= (si16)g_alcd.config.elk_target_max_abs_vel_cmps))
               && (   (p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.rel_x_cmps >= (si16)g_alcd.config.elk_target_min_rel_vel_cmps)
                   && (p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.rel_x_cmps <= (si16)g_alcd.config.elk_target_max_rel_vel_cmps))
#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
               && ((lat_ttc_ms < LAT_TTC_THRESHOLD_MS) || (MTLI_AbsSi16(lat_dtc_m) < LAT_DTC_THRESHOLD_CM))
#endif
               )
            {
                ret = TRUE;
            }
        }
        else
        {
            if (obj_x_cm < *p_critical_dist_cm)
            {
                ret = TRUE;
            }
        }
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
        *p_critical_dist_cm = 0;
    }
    return ret;
}

/**
 * \brief Check if the blind spot object is blocking the lane change.
 *
 * \param[in] index: The object index
 * \param[in] p_input: The worker input
 * \param[in] p_all_object_data: the object data
 * \param[out] p_obj_info: The object information
 * \return Whether the blind spot object is blocking lane change
 */
static bool_T SideObjectProcess(u8 index,
                                const struct ALCD_input_S *p_input,
                                const struct all_object_data_S *p_all_object_data,
                                struct ALCD_obj_S *p_obj_info)
{
    bool_T ret;

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        p_obj_info->ttc_ms = 0;
        p_obj_info->pox_cm = p_all_object_data->obj[index].rear_center_cm.x;
        p_obj_info->poy_cm = p_all_object_data->obj[index].rear_center_cm.y;
        p_obj_info->class  = p_input->dynamic_object_list->objects[index].classification_info.classification;
        p_obj_info->id     = (u8)p_input->dynamic_object_list->objects[index].track.id;
        ret = TRUE;
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Check if the front object is blocking the lane change.
 *
 * According the time gap or ttc to check if the front object is blocking the lane change.
 *
 * \param[in] index: The object index
 * \param[in] p_input: The worker input
 * \param[in] p_all_object_data: the object data
 * \param[out] p_obj_info: The object information
 * \return Whether the front object is blocking lane change
 */
static bool_T FrontObjectProcess(u8 index,
                                 const struct ALCD_input_S *p_input,
                                 const struct all_object_data_S *p_all_object_data,
                                 struct ALCD_obj_S *p_obj_info)
{
    bool_T ret;
    si16 obj_x_cm, s_critical_cm, host_v_cmps, rel_v_obj;
    u16 obj_ttc_ms;

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        obj_x_cm = p_all_object_data->obj[index].rear_center_cm.x - ((si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm + (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm);
        host_v_cmps = MTLI_ConvRoundF32ToSi16(p_input->host_state_gen->velocity_long_mps * MTLI_M_TO_CM_F32);
        rel_v_obj = p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps - host_v_cmps;
        obj_ttc_ms = ComputeTTC(obj_x_cm, rel_v_obj);
        s_critical_cm = MTLI_MulDivSatSi16(host_v_cmps, g_alcd.config.to_be_collis_timeGap_base_ms, S_TO_MS);

        /*output the ttc and  dtc if there is a valid object*/
        p_obj_info->ttc_ms = obj_ttc_ms;
        p_obj_info->pox_cm = obj_x_cm;
        p_obj_info->poy_cm = p_all_object_data->obj[index].rear_center_cm.y;
        p_obj_info->class  = p_input->dynamic_object_list->objects[index].classification_info.classification;
        p_obj_info->id     = (u8)p_input->dynamic_object_list->objects[index].track.id;

        if ((obj_x_cm < s_critical_cm) || (obj_ttc_ms < (u16)g_alcd.config.to_be_collis_threshold_ttc_ms))
        {
            ret = TRUE;
        }
        else
        {
            ret = FALSE;
        }
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Prepare output for shif in lane.
 *
 * Prepare output for shif in lane function.
 *
 * \param[in] p_relevant_shil_index: The relevent shil index list
 * \param[in] p_all_object_data: the object data
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void PrepareShiftInLaneOutput(const struct relevant_obj_index_S *p_relevant_shil_index,
                                     const struct all_object_data_S *p_all_object_data,
                                     const struct ALCD_input_S *p_input,
                                     const struct ALCD_output_S *p_output)
{
    if (TRUE == CalculateRearShilFlag(p_relevant_shil_index->rear_left, p_all_object_data))
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_left_hold = TRUE;
    }
    else
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_left_hold = FALSE;
    }

    if (TRUE == CalculateRearShilFlag(p_relevant_shil_index->rear_right, p_all_object_data))
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_right_hold = TRUE;
    }
    else
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_right_hold = FALSE;
    }

    if (TRUE == CalculateFrontShilFlag(p_relevant_shil_index->front_left, p_all_object_data, p_input))
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_left_hold = TRUE;
    }
    else
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_left_hold = FALSE;
    }

    if (TRUE == CalculateFrontShilFlag(p_relevant_shil_index->front_right, p_all_object_data, p_input))
    {

        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_right_hold = TRUE;
    }
    else
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_right_hold = FALSE;
    }

    if(TRUE == CalculateSideShilFlag(p_relevant_shil_index->side_left))
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_left_hold = TRUE;
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_left_hold = TRUE;
    }

    if(TRUE == CalculateSideShilFlag(p_relevant_shil_index->side_right))
    {
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_side_object_right_hold = TRUE;
        p_output->adj_lane_obj_info->shil_adjacent_lane_info.is_rear_object_right_hold = TRUE;
    }
}

/**
 * \brief Check if the ego vehicle should shift in lane for the front object.
 *
 * \param[in] index: The object index
 * \param[in] p_all_object_data: the object data
 * \param[in] p_input: The worker input
 * \return Whether the the ego vehicle should shift in lane
 */
static bool_T CalculateFrontShilFlag(u8 index,
                                     const struct all_object_data_S *p_all_object_data,
                                     const struct ALCD_input_S *p_input)
{
    bool_T ret;
    si16 obj_x_cm, rel_v_obj, host_v_cmps;
    u16 obj_ttc_ms;

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        obj_x_cm = p_all_object_data->obj[index].rear_center_cm.x
                   - ((si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm
                      + (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm);
        host_v_cmps = MTLI_ConvRoundF32ToSi16(p_input->host_state_gen->velocity_long_mps * MTLI_M_TO_CM_F32);
        rel_v_obj = p_input->dynamic_object_list->objects[index].vel_with_covar_matrix.abs_x_cmps - host_v_cmps;
        obj_ttc_ms = ComputeTTC(obj_x_cm, rel_v_obj);

        if (   (obj_ttc_ms < (u16)g_alcd.config.lcs_front_shil_active_ttc_ms)
            || (obj_x_cm < g_alcd.config.lcs_front_shil_active_dtc_cm))
        {
            ret = TRUE;
        }
        else
        {
            ret = FALSE;
        }
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Check if the ego vehicle should shift in lane for the blind spot object.
 *
 * \param[in] index: The object index
 * \return Whether the the ego vehicle should shift in lane
 */
static bool_T CalculateSideShilFlag(u8 index)
{
    bool_T ret;

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        /* no further check required */
        ret = TRUE;
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
    }

    return ret;
}

/**
 * \brief Check if the ego vehicle should shift in lane for the rear object.
 *
 * \param[in] index: The object index
 * \param[in] p_all_object_data: the object data
 * \return Whether the the ego vehicle should shift in lane
 */
static bool_T CalculateRearShilFlag(u8 index,
                                    const struct all_object_data_S *p_all_object_data)
{
    bool_T ret;

    if (index < (u8)CASP_EMOD_MAX_NUM_OBJECTS)
    {
        ret = MTLI_AbsSatSi16(p_all_object_data->obj[index].front_bumper_to_rear_center_cm) < g_alcd.config.lcs_rear_shil_active_dtc_cm;
    }
    else
    {
        XALCD_ERRT(U8_MAX == index, ERRT_ASSERT);
        ret = FALSE;
    }

    return ret;
}

/**
* \brief Clear the memory of the module output structure. Set version ID, timestamp and update count.
* Increment internal update counter.
*
* \param[in]  timestamp_us: timestamp in microseconds to be used for module output
* \param[out] p_output: the worker output
*/
static void PrepareAdjLaneObjInfoOutput(const u32 timestamp_us,
                                        const struct ALCD_output_S *p_output)
{
    struct CASP_adj_lane_object_info_S adj_lane_object_empty_info = { 0 };
    struct CASP_lane_objects_info_S lane_obj_info = { 0 };
    *(p_output->adj_lane_obj_info) = adj_lane_object_empty_info;
    p_output->adj_lane_obj_info->timestamp_us = timestamp_us;
    p_output->adj_lane_obj_info->update_count = g_alcd.update_count;
    *(p_output->lane_obj_info) = lane_obj_info;
    p_output->lane_obj_info->timestamp_us = timestamp_us;
    p_output->lane_obj_info->update_count = g_alcd.update_count;
}

/**
 * \brief  Calcuelate ttc for interest object
 *
 * \param[in] dist_cm: relevent bumper distance between object and ego(for front object ,the relevent bumper is front(ego)-rear(obj))
 * \param[in] rel_v_cmps: Relative velocity
 * \return ttc
 */
static u16 ComputeTTC(si16 dist_cm,
                      si16 rel_v_cmps)
{
    u16 ttc_ms;
    si8 sign_dist   = (dist_cm > 0) ? 1 : -1;
    si8 sign_vel    = (rel_v_cmps > 0) ? 1 : -1;

    if (0 == rel_v_cmps)
    {
        ttc_ms = U16_MAX;
    }
    else if ( sign_dist != sign_vel)
    {
        si32 ttc32_ms = MTLI_MulDivSatSi32((si32)dist_cm, S_TO_MS, (si32)rel_v_cmps);
        ttc_ms = (u16)MTLI_MinSi32((si32)U16_MAX, MTLI_AbsSatSi32(ttc32_ms));
    }
    else
    {
        ttc_ms = U16_MAX;
    }

    return ttc_ms;
}

/**
 * \brief compute distance between with ego rear bumper and object front bumper.
 *
 * \param[in] object: Struct of dynamic object from worker input.
 * \param[in] rear_x_cm: distance of object rear center.
 * \return distance for compute.
 */
static si16 ComputeFrontCenter2RearBumper(const struct CASP_dynamic_object_S *p_object,
                                          const struct GL2D_trig_S *p_trig,
                                          si16 rear_x_cm)
{
    si16 front_center_x_cm;
    front_center_x_cm = rear_x_cm + MTLI_MulDivSatSi16((si16)p_object->box.length_cm, p_trig->cos, MTLI_RES_SINCOS);
    /* add length of rear bumper to rear axle */
    front_center_x_cm += (si16)g_alcd.p_variant_config->veh_dimensions.vehicle_length_cm;
    front_center_x_cm -= (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm + (si16)g_alcd.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm;

    return front_center_x_cm;
}

#if defined(ENABLE_LATERAL_CONDITION) && (ENABLE_LATERAL_CONDITION == 1)
/**
 * \brief Compute rear target lateral TTC and DTC.
 *
 * \param[in] p_object: Object info from OBJD moudle.
 * \param[in] p_rear_center_cm: rear center point of object
 * \param[in] side: Indicate object in which side base ego coordinate.
 * \param[out] p_lat_ttc_ms: lateral ttc computed by lateral distance and relative velocity.
 * \param[out] p_lat_dtc_cm: lateral distance between ego and rear target.
 */
static void ComputeLateralCondition(const struct CASP_dynamic_object_S *p_object,
                                    const struct GL2D_point_S *p_rear_center_cm,
                                    u8 side,
                                    u16* p_lat_ttc_ms,
                                    si16* p_lat_dtc_cm)
{
    si16 delta_y_target2ego_cm;
    struct box_corner_S targe_box_point;

    ComputeCornerPoint(p_object, p_rear_center_cm, &targe_box_point);
    if (side == LEFT)
    {
        delta_y_target2ego_cm = targe_box_point.points_cm[PT_FR].y - (g_alcd.p_variant_config->veh_dimensions.vehicle_width_cm / 2);
        *p_lat_dtc_cm = MTLI_MaxSi16(delta_y_target2ego_cm, 0);
    }
    else if (side == RIGHT)
    {
        delta_y_target2ego_cm = targe_box_point.points_cm[PT_FL].y + (g_alcd.p_variant_config->veh_dimensions.vehicle_width_cm / 2);
        *p_lat_dtc_cm = MTLI_MinSi16(delta_y_target2ego_cm, 0);
    }
    else
    {
        *p_lat_dtc_cm = 0;
    }

    *p_lat_ttc_ms = ComputeTTC(*p_lat_dtc_cm, p_object->vel_with_covar_matrix.rel_y_cmps);
}
#endif
/**
 * \brief Get the relevant lane position y coordinate.
 *
 * \param[in] p_road_model: road model from ROMO.
 * \param[in] lane_position: which lane will be select.
 * \param[in] x_position_m: x-position will be used for computing y-position by 3rd polynomial.
 * \return lane position.y and the uinit is meter.
 */
static si16 GetRelevantLanePosY(const struct CASP_road_model_S *p_road_model,
                                si8 lane_position,
                                si16 x_position_cm)
{
    f32 ret_lane_y;
    struct MTLI_cubic_polynomial_f32_S poly_current = { 0 };
    f32 ego_half_width_m = ((f32)g_alcd.p_variant_config->veh_dimensions.vehicle_width_cm / 2.0F) * MTLI_CM_TO_M_F32;
    bool_T flag;

    switch (lane_position)
    {
    case CASP_BOUNDARY_IDX_LL:
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_LL].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_LL].quality))
        {
            poly_current.d = p_road_model->boundaries[CASP_BOUNDARY_IDX_LL].polynomial.d;
        }
        else
        {
            poly_current.d = ((f32)g_alcd.config.outer_line_lateral_dist_cm * MTLI_CM_TO_M_F32) + ego_half_width_m;
        }
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_L].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_L].quality))
        {
            /*rear left left line should be parallel to rear left line,so we use the same angle for the next left line"*/
            poly_current.c = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.c;
            if(     (g_alcd.config.threshold_x_front_dist_cm <  x_position_cm)
                &&  ((f32)p_road_model->boundaries[CASP_BOUNDARY_IDX_L].detect_end_m > ((f32)x_position_cm * MTLI_CM_TO_M_F32)))
            {
                poly_current.a = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.a;
                poly_current.b = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.b;
            }
        }

        flag = MTLI_EvalPoly3rdDegF32(&ret_lane_y, &poly_current, (f32)x_position_cm * MTLI_CM_TO_M_F32);
        XALCD_ERRT(flag, ERRT_HIGH);
        break;

    case CASP_BOUNDARY_IDX_L:
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_L].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_L].quality))
        {
            if(     (g_alcd.config.threshold_x_front_dist_cm <  x_position_cm)
                &&  ((f32)p_road_model->boundaries[CASP_BOUNDARY_IDX_L].detect_end_m > ((f32)x_position_cm * MTLI_CM_TO_M_F32)))
            {
                poly_current.a = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.a;
                poly_current.b = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.b;
            }
            poly_current.c = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.c;
            poly_current.d = p_road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d;
            flag = MTLI_EvalPoly3rdDegF32(&ret_lane_y, &poly_current, (f32)x_position_cm * MTLI_CM_TO_M_F32);
            XALCD_ERRT(flag, ERRT_HIGH);
        }
        else
        {
            ret_lane_y = ((f32)g_alcd.config.ego_line_lateral_dist_cm * MTLI_CM_TO_M_F32) + ego_half_width_m;
        }
        break;

    case CASP_BOUNDARY_IDX_R:
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_R].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_R].quality))
        {
            if(     (g_alcd.config.threshold_x_front_dist_cm <  x_position_cm)
                &&  ((f32)p_road_model->boundaries[CASP_BOUNDARY_IDX_R].detect_end_m > ((f32)x_position_cm * MTLI_CM_TO_M_F32)))
            {
                poly_current.a = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.a;
                poly_current.b = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.b;
            }
            poly_current.c = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.c;
            poly_current.d = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d;
            flag = MTLI_EvalPoly3rdDegF32(&ret_lane_y, &poly_current, (f32)x_position_cm * MTLI_CM_TO_M_F32);
            XALCD_ERRT(flag, ERRT_HIGH);
        }
        else
        {
            ret_lane_y = -((f32)g_alcd.config.ego_line_lateral_dist_cm * MTLI_CM_TO_M_F32) - ego_half_width_m;
        }
        break;

    case CASP_BOUNDARY_IDX_RR:
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_RR].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_RR].quality))
        {
            poly_current.d = p_road_model->boundaries[CASP_BOUNDARY_IDX_RR].polynomial.d;
        }
        else
        {
            poly_current.d = -((f32)g_alcd.config.outer_line_lateral_dist_cm * MTLI_CM_TO_M_F32) - ego_half_width_m;
        }
        if (   (CASP_LQ_NOT_AVAILABLE != p_road_model->boundaries[CASP_BOUNDARY_IDX_R].quality)
            && (CASP_LQ_LOW_QUALITY != p_road_model->boundaries[CASP_BOUNDARY_IDX_R].quality))
        {
            /*rear right right line should be parallel to rear right line,so we use the same angle for the next right line"*/
            if(     (g_alcd.config.threshold_x_front_dist_cm <  x_position_cm)
                &&  ((f32)p_road_model->boundaries[CASP_BOUNDARY_IDX_R].detect_end_m > ((f32)x_position_cm * MTLI_CM_TO_M_F32)))
            {
                poly_current.a = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.a;
                poly_current.b = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.b;
            }
            poly_current.c = p_road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.c;
        }

        flag = MTLI_EvalPoly3rdDegF32(&ret_lane_y, &poly_current, (f32)x_position_cm * MTLI_CM_TO_M_F32);
        XALCD_ERRT(flag, ERRT_HIGH);
        break;

    default:
        ret_lane_y = 0.0F;
        break;
    }

    return MTLI_ConvRoundF32ToSi16(ret_lane_y * MTLI_M_TO_CM_F32);
}

/**
 * \brief Get the relevant lane position y coordinate for all box corner points.
 *
 * \param[in] p_road_model: road model from ROMO.
 * \param[in] p_boxcorner: data include the coordinate of four points which are from four coneres of target vehicle.
 * \param[out] p_lane_positions_y: lane positions for all box corner points
 */
static void GetLanePositionsY(const struct CASP_road_model_S *p_road_model,
                             const struct box_corner_S *p_boxcorner,
                             struct lane_positions_y_S *p_lane_positions_y)
{
    u8 box_point_num;
    for(box_point_num = 0U; box_point_num < PT_NUM; ++box_point_num)
    {
        p_lane_positions_y->point_cm[box_point_num].left =
                GetRelevantLanePosY(p_road_model, CASP_BOUNDARY_IDX_L, p_boxcorner->points_cm[box_point_num].x);
        p_lane_positions_y->point_cm[box_point_num].left_left =
                GetRelevantLanePosY(p_road_model, CASP_BOUNDARY_IDX_LL, p_boxcorner->points_cm[box_point_num].x);
        p_lane_positions_y->point_cm[box_point_num].right =
                GetRelevantLanePosY(p_road_model, CASP_BOUNDARY_IDX_R, p_boxcorner->points_cm[box_point_num].x);
        p_lane_positions_y->point_cm[box_point_num].right_right =
                GetRelevantLanePosY(p_road_model, CASP_BOUNDARY_IDX_RR, p_boxcorner->points_cm[box_point_num].x);
    }
}

/**
 * \brief Get judggment result if the input lane assignment is correct.
 *
 * \param[in] p_boxcorner: data include the coordinate of four points which are from four coneres of target vehicle.
 * \param[in] p_lane_positions_y: lane positions for all box corner points
 * \param[in] laneassign: lane assignment is used to select which lane will be assign.
 * \return bool_T return whether the input lane assignment is correct.
 */
static bool_T IsLaneAssignValid(const struct box_corner_S *p_boxcorner,
                                const struct lane_positions_y_S *p_lane_positions_y,
                                enum CASP_lane_id_E laneassign)
{
    /* initialize return value based on laneassign due to different behaviour */
    bool_T ret = (laneassign == CASP_LI_EGO);
    u8 box_point_num;

    switch (laneassign)
    {
    case CASP_LI_EGO:
        for (box_point_num = 0U; box_point_num < PT_NUM; ++box_point_num)
        {
            if (   (p_boxcorner->points_cm[box_point_num].y < p_lane_positions_y->point_cm[box_point_num].right)
                || (p_boxcorner->points_cm[box_point_num].y > p_lane_positions_y->point_cm[box_point_num].left))
            {
                /* if any of the box points is not in the ego lane then object is not in the ego lane */
                ret = FALSE;
            }
        }
        break;

    case CASP_LI_LEFT:
        for (box_point_num = 0U; box_point_num < PT_NUM; ++box_point_num)
        {
            if (   (p_boxcorner->points_cm[box_point_num].y >= p_lane_positions_y->point_cm[box_point_num].left)
                && (p_boxcorner->points_cm[box_point_num].y <= p_lane_positions_y->point_cm[box_point_num].left_left))
            {
                /* if any of the box points is in the left lane then object is in left lane */
                ret = TRUE;
            }
        }
        break;

    case CASP_LI_RIGHT:
        for (box_point_num = 0U; box_point_num < PT_NUM; ++box_point_num)
        {
            if (   (p_boxcorner->points_cm[box_point_num].y >= p_lane_positions_y->point_cm[box_point_num].right_right)
                && (p_boxcorner->points_cm[box_point_num].y <= p_lane_positions_y->point_cm[box_point_num].right))
            {
                /* if any of the box points is in the right lane then object is in right lane */
                ret = TRUE;
            }
        }
        break;

    default:
        ret = FALSE;
        break;
    }

    return ret;
}

/**
 * \brief Checks that the input data can be processed
 * \details In addition to valid flags of the inputs, verifies that timestamp differences are small
 * and checks time since last module execution
 * \param[in] p_input Input data for the worker
 * \return TRUE if the given inputs are valid, FALSE otherwise
 */
static bool_T CheckInputs(const struct ALCD_input_S * const p_input)
{
    bool_T data_is_valid;

    /* if ALL input structs are valid */
    data_is_valid = p_input->road_model->valid;
    data_is_valid = data_is_valid && p_input->ego_path_gen->valid;
    data_is_valid = data_is_valid && p_input->host_state_gen->valid;
    data_is_valid = data_is_valid && p_input->dynamic_object_list->valid;
    data_is_valid = data_is_valid && p_input->dyn_obj_enrichment_list->valid;

    return data_is_valid;
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \brief This function sets the configuration of the worker to an initial state.
 * It is required to set all configuration types newly after the call of this function.
 *
 * It is required to call this function at first at startup.
 */
void ALCD_Init(void)
{
    /* Reset that worker configurations were set. */
    g_alcd.config_is_set = FALSE;
    g_alcd.var_config_is_set = FALSE;

    g_alcd.status = CASP_SC_ERROR;
    g_alcd.error = CASP_EC_SETUP_INCOMPLETE;
}

/**
* \brief Sets the variant dependent configuration parameters of the worker.
*
* It is required to set this config type at first.
* It is required to set a valid variant config before the first call of ALCD_Update().
* It is required to call ALCD_Reset() after setting the worker configurations (regard comments at ALCD_Reset()).
*
* \param[in] p_config    Pointer to the configuration structure.
*
* \return TRUE if config was set successfully, FALSE if config points to NULL.
*/
bool_T ALCD_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_alcd.p_variant_config = p_config;
        g_alcd.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XALCD_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}

/**
* \brief Get the current set configuration parameters of the worker. If no valid config was set yet this function will return
* the default configuration parameters of the worker.
*
* \param[in,out] p_config    Pointer to component configuration structure.
*/
void ALCD_GetConfig(struct ALCD_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (g_alcd.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_alcd.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XALCD_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
* \brief Sets the worker configuration.
*
* It is required to call this interface after ALCD_SetVariantConfig() at startup.
* It is required to set a valid config before the first call of ALCD_Update().
* It is required to call ALCD_Reset() after setting the worker configurations (regard comments at ONCD_Reset()).
*
* \param[in] p_config    Pointer to component configuration structure.
*
* \return TRUE if the given config was set, FALSE if:
*         - one or more of the given configuration parameters are not in the specified range
*         - config points to NULL
*/
bool_T ALCD_SetConfig(const struct ALCD_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        /* Check if all config parameters are in the specified range. */
        g_alcd.config = *p_config;
        g_alcd.config_is_set = TRUE;
        config_valid = TRUE;
    }
    else
    {
        XALCD_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

/**
 * \brief This function sets all worker internal variables to initial default values (except for variables related to the
 * different worker configuration types, the set configuration won't be changed).
 *
 * It is required to call this function at startup before the first call of ALCD_Update() or when the system shall be
 * reset.
 *
 * It is required that all worker configuration parameter types (volatile, non-volatile, variant) are set and valid
 * before the call of this function. If this function fails it will not be possible to call ALCD_Update().
 */
void ALCD_Reset(void)
{
    if (   (g_alcd.var_config_is_set)
        && (g_alcd.config_is_set)
        )
    {
        g_alcd.update_count = 0U;
        g_alcd.status = CASP_SC_STANDBY;
        g_alcd.error = CASP_EC_NONE;
        g_alcd.is_startup_complete = FALSE;
    }
    else
    {
        g_alcd.status = CASP_SC_ERROR;
        g_alcd.error = CASP_EC_CONFIG_INVALID;
    }
}

/**
* \brief Update function of the worker. The output data is derived from the given input data.
*
* It is required to set all worker configuration types and to call ALCD_Reset() before the first call of this function.
* It is required that the worker is in state CASP_SC_STANDBY before the call of this function.
* It is required to call ALCD_GetState() and ALCD_GetError() afterwards to check if an error occurred during execution
* of the function.
* It is required to call ALCD_Reset() in case the worker goes into state CASP_SC_ERROR with error code
* CASP_EC_CRITICAL after the call of this function.
*
* \param[in]     input     Input data for the worker.
* \param[in,out] output    Output data of the worker.
*/
void ALCD_Update(const struct ALCD_input_S input,
                 struct ALCD_output_S output)
{
    /* invalidate all output */
    SetOutputInvalid(&output);

    if (CASP_SC_STANDBY == g_alcd.status)
    {
        /* check all outputs */
        if (
            (NULL != output.adj_lane_obj_info)
           )
        {
            g_alcd.status = CASP_SC_UPDATING;

            /* TODO DEV: the developer has to decide if the output can be split in several output groups or not */
            Process(&input, &output);
            ++g_alcd.update_count;
            if (CASP_SC_ERROR != g_alcd.status)
            {
                g_alcd.status = CASP_SC_STANDBY;
            }
        }
        else
        {
            g_alcd.error = CASP_EC_OUTPUT_NULL;
            g_alcd.status = CASP_SC_ERROR;
            XALCD_ERRT(NULL != output.adj_lane_obj_info, ERRT_HIGH);
        }
    }
    else if (CASP_SC_ERROR != g_alcd.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_alcd.error = CASP_EC_NOT_IN_STANDBY;
        g_alcd.status = CASP_SC_ERROR;
    }
    else
    {
        /* keep old error code */
    }
}

/**
* \brief Returns the current worker state.
*/
enum CASP_status_code_E ALCD_GetState(void)
{
    return g_alcd.status;
}

/**
* \brief Returns the current worker error code.
*
* ATTENTION:
* - In case the returned code is CASP_EC_CRITICAL it is required to call ALCD_Reset() before further
*   processing with ALCD_Update() can be done!
* - In case the returned code is CASP_EC_NOT_IN_STANDBY the error code will be reset after the call of this function.
*   If the worker is still not in state CASP_SC_STANDBY after the next call of ALCD_Update() the error code
*   CASP_EC_NOT_IN_STANDBY will be set again.
*/
enum CASP_error_code_E ALCD_GetError(void)
{
    enum CASP_error_code_E ret_val = g_alcd.error;

    if (CASP_SC_ERROR != g_alcd.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_alcd.error = CASP_EC_NONE;
    }

    return ret_val;
}

#ifdef XALCD_DBG_ENABLE
/**
* \brief Get the worker debug information.
*
* \param[in, out] p_dbg_data    Pointer to the worker debug data structure.
*
* \verification
* \vrevw
*/
void ALCD_GetDebugData(struct ALCD_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_alcd_debug;
    }
    else
    {
        XALCD_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif /* XALCD_DBG_ENABLE */

/**
 * end of doxygen command ingroup
 * \}
 */
