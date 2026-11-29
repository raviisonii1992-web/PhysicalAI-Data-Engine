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
 * \file objs.c
 * \ingroup OBJS
 * \brief Object fusion supervision
 *
 * Owner: Luis-Yuan LIU
 *
 */

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdbool.h"
#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "objs.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "mtlifloat.h"
#include "mtlisiconv.h"

/**
 * \addtogroup OBJS
 * \{
 */
/******************************************************************************/
/*             Definition of local symbolic constants and Macros             */
/******************************************************************************/
/* XOBJS_ENABLE_SCV_RCV_CHECK is TRUE: check the timestamp tolerance for side and rear CV */
/* XOBJS_ENABLE_SCV_RCV_CHECK is FALSE: Skip checking the timestamp tolerance for side and rear CV */
#define XOBJS_ENABLE_SCV_RCV_CHECK  1

/* OBJS main functions shall be called each 40ms as it monitors 40ms task OBJD */
/** \brief Software cycle time in seconds. */
#define OBJD_CYCLE_TIME_S (0.04F)  /* 0.04s */ 
/** \brief Debounce time for Check #4 in OBJS worker (240ms). */
#define CHECK4_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #5 in OBJS worker (240ms). */
#define CHECK5_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #7 in OBJS worker (240ms). */
#define CHECK7_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #8 in OBJS worker (240ms). */
#define CHECK8_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #9 in OBJS worker (240ms). */
#define CHECK9_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #10 in OBJS worker (240ms). */
#define CHECK10_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #10 in OBJS worker (240ms). */
#define CHECK11_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Check #13 in OBJS worker (240ms). */
#define CHECK13_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for an FCV object ID to be considered stable for Check #13 (500ms). */
#define CHECK13_FCV_ID_DEBOUNCE_CYCLES (125U) /* 5000ms / 40ms cycle time = 125, rounded up */
/** \brief Debounce time for Timestamp Refresh Check in OBJS worker (240ms). */
#define OBJS_TS_REFRESH_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for Timestamp Tolerance Check in OBJS worker (240ms). */
#define OBJS_TS_TOL_DEBOUNCE_CYCLES (6U)
/** \brief Debounce time for a timestamp to be considered frozen (3 cycles). */
#define TIMESTAMP_UNCHANGED_DEBOUNCE_CYCLES (3U)

/** Define macros for the array size and indices */
#define OBJS_NUM_REF_TIMESTAMPS            (8U)
#define OBJS_COM_MCU_TS_START_US_IDX       (0U)
#define OBJS_S_ODT_TIMESTAMP_US_IDX        (1U)
#define OBJS_S_BB_XX_TIMESTAMP_US_IDX      (2U)
#define OBJS_TIMESTAMP_MFR_US_IDX          (3U)
#define OBJS_TIMESTAMP_FL_US_IDX           (4U)
#define OBJS_TIMESTAMP_FR_US_IDX           (5U)
#define OBJS_TIMESTAMP_RL_US_IDX           (6U)
#define OBJS_TIMESTAMP_RR_US_IDX           (7U)

/** \brief Full circle in degrees. */
#define FULL_CIRCLE_DEG (360.0F)

/** \brief Half circle in degrees. */
#define HALF_CIRCLE_DEG (180.0F)

/** \brief Quarter circle in degrees. */
#define QUARTER_CIRCLE_DEG (90.0F)

/** \brief Percent to float conversion factor. */
#define PERCENT_TO_FLOAT_FACTOR (100.0F)

/** \brief Thresholds for Check #13 */
#define CHECK13_FCV_MIN_OBJ_COUNT      (2U)
#define CHECK13_FCV_MIN_LONG_DIST_CM   (100)      /* 1m */
#define CHECK13_FCV_MAX_LONG_DIST_CM   (10000)    /* 100m */
#define CHECK13_FCV_MIN_LAT_DIST_CM    (-600)    /* Left 6m */
#define CHECK13_FCV_MAX_LAT_DIST_CM    (600)     /* Right 6m */
#define CHECK13_FCV_MAX_ABS_LONG_VELOCITY_CMPS    (0)     /*  0cmp */

#define OBJS_INT_NUM_BOX_CORNERS (4U)

/** Default values defined for structure OBJS_cfg_S */
#define OBJS_CFG_DEF \
    {                                                                                        \
    { 200.0F, 700.0F, 1200.0F },                        /* check8_speed_axis_cmps */           \
    { 40.0F, 40.0F, 40.0F },                            /* check8_tolerance_axis_deg */        \
    10.8F,                                              /* orientation_tolerance_threshold */  \
    0.4F,                                               /* check8_angle_filter_alpha */        \
    4166.7F,                                            /* max_rear_obj_speed_cmps (150km/h) */\
    400U,                                               /* timestamp_gap_threshold_ms */       \
    80U,                                                /* min_distance_cm */                  \
    40000U,                                             /* max_distance_cm */                  \
    50U,                                                /* min_length_cm  */                   \
    5000U,                                              /* max_length_cm  */                   \
    15U,                                                /* min_width_cm */                     \
    400U,                                               /* max_width_cm */                     \
    6667U,                                              /* max_abs_obj_speed_cmps */           \
    15000U,                                             /* check11_dist_threshold_cm */        \
    7500U,                                              /* ahead_abs_dist_threshold_cm */      \
    7500U,                                              /* behind_abs_dist_threshold_cm */     \
    100U,                                               /* check8_stat_abs_spd_thr_cmps */     \
    1389U,                                              /* check8_stat_ego_spd_thr_cmps */     \
    10000U,                                             /* check8_lateral_dist_threshold_mm */ \
    2000U,                                              /* ttc_ms */                           \
    -10,                                                /* check8_rear_rel_vel_x_thr_cmps */   \
    { 5000U, 3000U, 1000U, 80U },                       /* check7_dist_axis_cm */              \
    { 6U, 15U, 25U, 30U }                               /* check7_error_threshold_pct */       \
    }

/** Minimum values defined for structure OBJS_cfg_S */
#define OBJS_CFG_MIN \
    {                                                                                        \
    { 0.0F, 0.0F, 0.0F },                               /* check8_speed_axis_cmps */           \
    { 0.0F, 0.0F, 0.0F },                               /* check8_tolerance_axis_deg */        \
    0.0F,                                               /* orientation_tolerance_threshold */  \
    0.0F,                                               /* check8_angle_filter_alpha */        \
    1666.7F,                                            /* max_rear_obj_speed_cmps (60km/h) */ \
    40U,                                                /* timestamp_gap_threshold_ms */       \
    64U,                                                /* min_distance_cm (0.64m) */          \
    25600U,                                             /* max_distance_cm (256m) */           \
    50U,                                                /* min_length_cm (0.5m) */             \
    1000U,                                              /* max_length_cm (10m) */              \
    15U,                                                /* min_width_cm (0.15m) */             \
    150U,                                               /* max_width_cm (1.5m) */              \
    2500U,                                              /* max_abs_obj_speed_cmps */           \
    5000U,                                              /* check11_dist_threshold_cm */        \
    5000U,                                              /* ahead_abs_dist_threshold_cm */      \
    5000U,                                              /* behind_abs_dist_threshold_cm */     \
    0U,                                                 /* check8_stat_abs_spd_thr_cmps */     \
    1000U,                                              /* check8_lateral_dist_threshold_mm */ \
    0U,                                                 /* check8_stat_ego_spd_thr_cmps */     \
    800U,                                               /* ttc_ms */                           \
    -50,                                                /* check8_rear_rel_vel_x_thr_cmps */   \
    { 2500U, 1500U, 500U, 20U },                        /* check7_dist_axis_cm */              \
    { 1U, 1U, 1U, 1U }                                  /* check7_error_threshold_pct */       \
    }

/** Maximum values defined for structure OBJS_cfg_S */
#define OBJS_CFG_MAX \
    {                                                                                        \
    { 7500.0F, 7500.0F, 7500.0F },                      /* check8_speed_axis_cmps */            \
    { 90.0F, 90.0F, 90.0F },                            /* check8_tolerance_axis_deg */         \
    36.0F,                                              /* orientation_tolerance_threshold */   \
    1.0F,                                               /* check8_angle_filter_alpha */         \
    8333.3F,                                            /* max_rear_obj_speed_cmps (300km/h) */ \
    500U,                                               /* timestamp_gap_threshold_ms */        \
    300U,                                               /* min_distance_cm (3m) */              \
    60000U,                                             /* max_distance_cm (600m) */            \
    150U,                                               /* min_length_cm (1.5m) */              \
    10000U,                                             /* max_length_cm (100m) */              \
    60U,                                                /* min_width_cm (0.6m) */               \
    500U,                                               /* max_width_cm (5m) */                 \
    7500U,                                              /* max_abs_obj_speed_cmps */            \
    38400U,                                             /* check11_dist_threshold_cm */         \
    20000U,                                             /* ahead_abs_dist_threshold_cm */       \
    20000U,                                             /* behind_abs_dist_threshold_cm */      \
    500U,                                               /* check8_stat_abs_spd_thr_cmps */      \
    3000U,                                              /* check8_stat_ego_spd_thr_cmps */      \
    20000U,                                             /* check8_lateral_dist_threshold_mm */  \
    10000U,                                             /* ttc_ms */                            \
    200,                                                /* check8_rear_rel_vel_x_thr_cmps */    \
    { 10000U, 6000U, 2000U, 300U },                     /* check7_dist_axis_cm */               \
    { 50U, 50U, 50U, 50U }                              /* check7_error_threshold_pct */        \
    }

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
 * \brief Structure to hold previous object data.
 */
struct prev_obj_data_S
{
    /**
     * Previous x position of each object.
     */
    f32 x_mm;
    /**
     * Previous y position of each object.
     */
    f32 y_mm;
    /**
     * Previous dead_probability of each object.
     */
    f32 dead_probability;
    /**
     * Previous x relative velocity of each object.
     */
    si16 rel_vel_x_cmps;
    /**
     * Previous y relative velocity of each object.
     */
    si16 rel_vel_y_cmps;
    /**
     * Previous track_id of each object.
     */
    u8 track_id;
    /**
     * Previous valid state of each object.
     */
    bool_T valid;
};

/**
 * \brief State for tracking FCV objects for Check #13.
 */
struct check13_fcv_state_S
{
    u8 obj_id;           /**< The ID of the tracked FCV object. */
    u8 debounce_counter; /**< The persistence counter for this object. */
};


/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct objs_data_S
{
    /**
     * worker configuration
     */
    struct OBJS_cfg_S config;
    /**
     * Previous data of each object.
     */
    struct prev_obj_data_S previous_data[OBJS_MAX_NUM_EXT_DYN];
    /**
     * State for tracking FCV objects for Check #13.
     */
    struct check13_fcv_state_S check13_fcv_states[OBJS_MAX_NUM_FCV];
    /**
     * Absolute velocity angle for Check #8.
     */
    f32 check8_abs_vel_angle_deg[OBJS_MAX_NUM_EXT_DYN];
    /**
     * Previous timestamp of objects.
     */
    u32 previous_timestamp_2us;
    /**
     * Previous s_odt_time_stamp_us to detect if it's frozen.
     */
    u32 previous_s_odt_time_stamp_us;
    /**
     * Previous s_bb_time_stamp_us to detect if it's frozen.
     */
    u32 previous_s_bb_time_stamp_us;
    /**
     * status of worker
     */
    enum OBJS_status_code_E status;
    /**
     * error code of worker
     */
    enum OBJS_error_code_E error;
    /**
     * Debounce counter for Check #4.
     */
    u8 check4_debounce_counter;
    /**
     * Debounce counter for Check #5.
     */
    u8 check5_debounce_counter;
    /**
     * Debounce counter for Check #7.
     */
    u8 check7_debounce_counter;
    /**
     * Debounce counter for Check #8.
     */
    u8 check8_debounce_counter;
    /**
     * Debounce counter for Check #9.
     */
    u8 check9_debounce_counter;
    /**
     * Debounce counter for Check #10.
     */
    u8 check10_debounce_counter;
    /**
     * Debounce counter for Check #11.
     */
    u8 check11_debounce_counter;
    /**
     * Debounce counter for Check #13.
     */
    u8 check13_debounce_counter;
    /**
     * Debounce counter for frozen s_odt_time_stamp_us.
     */
    u8 s_odt_ts_unchanged_counter;
    /**
     * Debounce counter for frozen s_bb_time_stamp_us.
     */
    u8 s_bb_ts_unchanged_counter;
    /**
     * Debounce counter for Timestamp Refresh Check.
     */
    u8 ts_ref_deb_cnt;
    /**
     * Debounce counter for Timestamp Tolerance Check.
     */
    u8 ts_tol_deb_cnt;
    /**
     * check4 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 4.
     */
    bool_T check4_fault_flag;
    /**
     * check5 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 5.
     */
    bool_T check5_fault_flag;
    /**
     * check7 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 7.
     */
    bool_T check7_fault_flag;
    /**
     * check8 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 8.
     */
    bool_T check8_fault_flag;
    /**
     * check9 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 9.
     */
    bool_T check9_fault_flag;
    /**
     * check10 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 10.
     */
    bool_T check10_fault_flag;
    /**
     * check11 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 11.
     */
    bool_T check11_fault_flag;
    /**
     * check13 fault flag.
     * This flag is used to indicate if there is a fault where FrontCV sees a close car/truck but OBJD does not.
     */
    bool_T check13_fault_flag;
    /**
     * Timestamp Refresh Check fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to the timestamp refresh check.
     * This check verifies if the timestamps of the input objects are being refreshed as expected.
     */
    bool_T ts_ref_check_fault_flag;
    /**
     * Timestamp Tolerance Check fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to the timestamp tolerance check.
     * This check verifies if the timestamps of the input objects are within an acceptable tolerance range.
     */
    bool_T ts_tole_check_fault_flag;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;
};



/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct objs_data_S g_objs;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static INLINE f32 SquarF32(f32 base);
static void GetDefaultConfig(struct OBJS_cfg_S *p_config);
static bool_T IsConfigObjsValid(const struct OBJS_cfg_S *p_config);
static void CalculateAbsoluteVelocities(const struct OBJS_ext_dyn_object_S *p_object, f32 host_veh_long_spd_cmps, f32 host_yaw_rate_rad_s, f32 *p_abs_x_cmps, f32 *p_abs_y_cmps);
static u8 FindObjectIndexByTrackId(const struct OBJS_input_S *p_input, u8 track_id);
static u8 FindFcvObjectIndex(u8 obj_id);
static void Check4_OrientationConsistency(const struct OBJS_input_S *p_input);
static void Check5_InvalidObjDataConsistency(const struct OBJS_input_S *p_input);
static void Check7_DistanceError(const struct OBJS_input_S *p_input);
static void Check8_OrientationTolerance(const struct OBJS_input_S *p_input);
static void Check9_DistanceRange(const struct OBJS_input_S *p_input);
static void Check10_ObjectDimensions(const struct OBJS_input_S *p_input);
static void Check11_ObjectSpeed(const struct OBJS_input_S *p_input);
static void Check13_FrontCvObjdMismatch(const struct OBJS_input_S *p_input);
static void DebounceCheck(bool_T check_failed, u8* debounce_counter, u8 debounce_cycles, bool_T *fault_flag);
static void TimestampRefreshCheck(const struct OBJS_input_S *p_input);
static void TimestampToleranceCheck(const struct OBJS_input_S *p_input);
static void UpdatePreviousObjectData(const struct OBJS_input_S *p_input);
static void Process(const struct OBJS_input_S *p_input, struct OBJS_output_S *p_output);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * \brief Calculates the square of a float number.
 *
 * This function takes a float number as input and returns its square.
 *
 * \param[in] base: The base number to be squared.
 * \return The square of the base number.
 */
static INLINE f32 SquarF32(f32 base)
{
    return base * base;
}

/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultConfig(struct OBJS_cfg_S *p_config)
{
    struct OBJS_cfg_S temp_cfg = OBJS_CFG_DEF;
    *p_config                  = temp_cfg;
}

/**
 * \brief Checks if the provided OBJS configuration is valid.
 *
 * This function validates the input configuration parameters against predefined
 * minimum and maximum values.
 *
 * \param[in] p_config Pointer to the OBJS configuration structure to be validated.
 * \return TRUE if the configuration is valid, FALSE otherwise.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1256}
 * \req{2126_SyERS_OBJS, 96}
 * 
 */
static bool_T IsConfigObjsValid(const struct OBJS_cfg_S *p_config)
{
    struct OBJS_cfg_S min_config = OBJS_CFG_MIN;
    struct OBJS_cfg_S max_config = OBJS_CFG_MAX;
    bool_T cfg_valid             = TRUE;
    u8 i;

    /* Range check of the configuration, ordered according to the struct definition */
    for (i = 0U; i < OBJS_CHECK8_MAX_LUT_SIZE; i++)
    {
        MTLI_RangeCheckF32(&cfg_valid, p_config->check8_speed_axis_cmps[i],
                                        min_config.check8_speed_axis_cmps[i],
                                        max_config.check8_speed_axis_cmps[i]);
        MTLI_RangeCheckF32(&cfg_valid, p_config->check8_tolerance_axis_deg[i],
                                        min_config.check8_tolerance_axis_deg[i],
                                        max_config.check8_tolerance_axis_deg[i]);
    }

    MTLI_RangeCheckF32(&cfg_valid, p_config->orientation_tolerance_threshold,
                                   min_config.orientation_tolerance_threshold,
                                   max_config.orientation_tolerance_threshold);
    MTLI_RangeCheckF32(&cfg_valid, p_config->check8_angle_filter_alpha,
                                   min_config.check8_angle_filter_alpha,
                                   max_config.check8_angle_filter_alpha);
    MTLI_RangeCheckF32(&cfg_valid, p_config->max_rear_obj_speed_cmps,
                                   min_config.max_rear_obj_speed_cmps,
                                   max_config.max_rear_obj_speed_cmps);

    MTLI_RangeCheckU32(&cfg_valid, p_config->timestamp_gap_threshold_ms,
                                   min_config.timestamp_gap_threshold_ms,
                                   max_config.timestamp_gap_threshold_ms);

    MTLI_RangeCheckU16(&cfg_valid, p_config->min_distance_cm,
                                   min_config.min_distance_cm,
                                   max_config.min_distance_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_distance_cm,
                                   min_config.max_distance_cm,
                                   max_config.max_distance_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->min_length_cm,
                                   min_config.min_length_cm,
                                   max_config.min_length_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_length_cm,
                                   min_config.max_length_cm,
                                   max_config.max_length_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->min_width_cm,
                                   min_config.min_width_cm,
                                   max_config.min_width_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_width_cm,
                                   min_config.max_width_cm,
                                   max_config.max_width_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_abs_obj_speed_cmps,
                                   min_config.max_abs_obj_speed_cmps,
                                   max_config.max_abs_obj_speed_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->check11_dist_threshold_cm,
                                   min_config.check11_dist_threshold_cm,
                                   max_config.check11_dist_threshold_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->ahead_abs_dist_threshold_cm,
                                   min_config.ahead_abs_dist_threshold_cm,
                                   max_config.ahead_abs_dist_threshold_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->behind_abs_dist_threshold_cm,
                                   min_config.behind_abs_dist_threshold_cm,
                                   max_config.behind_abs_dist_threshold_cm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->check8_stat_abs_spd_thr_cmps,
                                   min_config.check8_stat_abs_spd_thr_cmps,
                                   max_config.check8_stat_abs_spd_thr_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->check8_stat_ego_spd_thr_cmps,
                                   min_config.check8_stat_ego_spd_thr_cmps,
                                   max_config.check8_stat_ego_spd_thr_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->check8_lateral_dist_threshold_mm,
                                   min_config.check8_lateral_dist_threshold_mm,
                                   max_config.check8_lateral_dist_threshold_mm);
    MTLI_RangeCheckU16(&cfg_valid, p_config->ttc_ms,
                                   min_config.ttc_ms,
                                   max_config.ttc_ms);
    MTLI_RangeCheckSi16(&cfg_valid, p_config->check8_rear_rel_vel_x_thr_cmps,
                                   min_config.check8_rear_rel_vel_x_thr_cmps,
                                   max_config.check8_rear_rel_vel_x_thr_cmps);
    
    for (i = 0U; i < OBJS_CHECK7_MAX_LUT_SIZE; i++)
    {
        MTLI_RangeCheckU16(&cfg_valid, p_config->check7_dist_axis_cm[i],
                                       min_config.check7_dist_axis_cm[i],
                                       max_config.check7_dist_axis_cm[i]);
        MTLI_RangeCheckU8(&cfg_valid, p_config->check7_error_threshold_pct[i],
                                      min_config.check7_error_threshold_pct[i],
                                      max_config.check7_error_threshold_pct[i]);
    }

    /* Check that the distance axis for check 7 is monotonically decreasing */
    for (i = 0U; i < (OBJS_CHECK7_MAX_LUT_SIZE - 1U); i++)
    {
        if (p_config->check7_dist_axis_cm[i] < p_config->check7_dist_axis_cm[i + 1U])
        {
            cfg_valid = FALSE;
        }
    }
    
    return cfg_valid;
}

/**
 * \brief Generic debounce check function.
 *
 * This function implements a debounce mechanism for a given check.
 * It increments a counter if the check fails and sets a fault flag if the
 * counter exceeds a threshold. If the check passes, the counter is reset,
 * and the fault flag is cleared.
 *
 * \param[in] check_failed: Boolean indicating if the check failed.
 * \param[inout] debounce_counter: Pointer to the debounce counter.
 * \param[in] debounce_cycles: The number of cycles the check must fail before a fault is set.
 * \param[inout] fault_flag: Pointer to the fault flag.
 */
static void DebounceCheck(bool_T check_failed, u8* debounce_counter, u8 debounce_cycles, bool_T *fault_flag)
{
    if (check_failed)
    {
        if (*debounce_counter < debounce_cycles)
        {
            (*debounce_counter)++;
        }
        else
        {
            *fault_flag = TRUE;
        }
    }
    else
    {
        *debounce_counter = 0;
        *fault_flag = FALSE;
    }
}

/**
 * \brief Finds the index of an object in the current cycle based on its track ID.
 *
 * This function searches for an object in the current cycle's object array
 * that matches the given track ID.
 *
 * \param[in] p_input: Pointer to the input data structure.
 * \param[in] track_id: The track ID to search for.
 * \return The index of the object in the current cycle's array if found,
 *         or OBJS_MAX_NUM_EXT_DYN if not found.
 */
static u8 FindObjectIndexByTrackId(const struct OBJS_input_S *p_input, u8 track_id)
{
    u8 ret_val = OBJS_MAX_NUM_EXT_DYN;
    for (u8 j = 0U; j < OBJS_MAX_NUM_EXT_DYN; j++)  /*check 'j < OBJS_MAX_NUM_EXT_DYN' to avoid array out of bounds*/
    {
        if ((p_input->objects[j].valid) && (p_input->objects[j].track_id == track_id))
        {
            ret_val = j;
            break;
        }
    }
    return ret_val;
}

/**
 * \brief Finds the index of a tracked FCV object state by its ID.
 *
 * \param[in] obj_id The ID of the FCV object to find.
 * \return The index in the g_objs.check13_fcv_states array, or OBJS_MAX_NUM_FCV if not found.
 */
static u8 FindFcvObjectIndex(u8 obj_id)
{
    u8 index = OBJS_MAX_NUM_FCV;
    for (u8 i = 0U; i < OBJS_MAX_NUM_FCV; i++)
    {
        if (g_objs.check13_fcv_states[i].obj_id == obj_id)
        {
            index = i;
            break;
        }
    }
    return index;
}

/**
 * \brief Calculates the absolute velocities of an object.
 *
 * This function computes the absolute x and y velocities (cm/s) of an object
 * based on its relative velocity, host vehicle speed, and yaw rate.
 *
 * \param[in] p_object Pointer to the object data.
 * \param[in] host_veh_long_spd_cmps Host vehicle longitudinal speed in cm/s.
 * \param[in] host_yaw_rate_rad_s Host vehicle yaw rate in rad/s.
 * \param[out] p_abs_x_cmps Pointer to store the calculated absolute x velocity in cm/s.
 * \param[out] p_abs_y_cmps Pointer to store the calculated absolute y velocity in cm/s.
 * \return N/A
 */
static void CalculateAbsoluteVelocities(const struct OBJS_ext_dyn_object_S *p_object, f32 host_veh_long_spd_cmps, f32 host_yaw_rate_rad_s, f32 *p_abs_x_cmps, f32 *p_abs_y_cmps)
{
    // Calculate absolute x velocity in cm/s
    *p_abs_x_cmps = host_veh_long_spd_cmps + ((f32)p_object->rel_vel_x_cmps) - (p_object->y_mm * MTLI_MM_TO_CM_F32 * host_yaw_rate_rad_s);

    // Calculate absolute y velocity in cm/s
    *p_abs_y_cmps = ((f32)p_object->rel_vel_y_cmps) + (p_object->x_mm * MTLI_MM_TO_CM_F32 * host_yaw_rate_rad_s);   
}

/**
 * \brief Implements Timestamp Refresh Check: Plausibility check for object timestamp refresh.
 *
 * This function checks if the timestamp of the input objects is being refreshed.
 * It sets the objs_ts_ref_check_fault_flag if the timestamp is not refreshed
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1266}
 * \req{2126_SyERS_OBJS, 92}
 */
static void TimestampRefreshCheck(const struct OBJS_input_S *p_input)
{
    bool_T check_failed = FALSE;

    if(p_input->objects_timestamp_2us == g_objs.previous_timestamp_2us)
    {
        check_failed = TRUE;
    }

    DebounceCheck(check_failed, &g_objs.ts_ref_deb_cnt, OBJS_TS_REFRESH_DEBOUNCE_CYCLES, &g_objs.ts_ref_check_fault_flag);
    g_objs.previous_timestamp_2us = p_input->objects_timestamp_2us;
}


/**
 * \brief Implements Timestamp Tolerance Check: Plausibility check for object timestamp tolerance.
 *
 * This function checks if the timestamp of the input objects is within an acceptable tolerance range.
 * It sets the objs_ts_tole_check_fault_flag if the timestamp is out of tolerance
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1267}
 * \req{2126_SyERS_OBJS, 93}
 */
static void TimestampToleranceCheck(const struct OBJS_input_S *p_input)
{
    u32 ref_timestamp_array[OBJS_NUM_REF_TIMESTAMPS];
    bool_T check_failed = FALSE;

    ref_timestamp_array[OBJS_COM_MCU_TS_START_US_IDX] = p_input->com_frame_mcu_ts_start_us;
    ref_timestamp_array[OBJS_S_ODT_TIMESTAMP_US_IDX] = p_input->s_odt_time_stamp_us;
    ref_timestamp_array[OBJS_S_BB_XX_TIMESTAMP_US_IDX] = p_input->s_bb_time_stamp_us;
    ref_timestamp_array[OBJS_TIMESTAMP_MFR_US_IDX] = p_input->time_stamp_mfr_us;
    ref_timestamp_array[OBJS_TIMESTAMP_FL_US_IDX] = p_input->time_stamp_fl_us;
    ref_timestamp_array[OBJS_TIMESTAMP_FR_US_IDX] = p_input->time_stamp_fr_us;
    ref_timestamp_array[OBJS_TIMESTAMP_RL_US_IDX] = p_input->time_stamp_rl_us;
    ref_timestamp_array[OBJS_TIMESTAMP_RR_US_IDX] = p_input->time_stamp_rr_us;
    
#if (XOBJS_ENABLE_SCV_RCV_CHECK)
    /* Check if s_odt_time_stamp_us (Rear CV) is frozen */
    if (p_input->s_odt_time_stamp_us == g_objs.previous_s_odt_time_stamp_us)
    {
        if (g_objs.s_odt_ts_unchanged_counter < TIMESTAMP_UNCHANGED_DEBOUNCE_CYCLES)
        {
            g_objs.s_odt_ts_unchanged_counter++;
        }
    }
    else
    {
        g_objs.s_odt_ts_unchanged_counter = 0U;
    }
    g_objs.previous_s_odt_time_stamp_us = p_input->s_odt_time_stamp_us;

    /* Check if s_bb_time_stamp_us (Side CV) is frozen */
    if (p_input->s_bb_time_stamp_us == g_objs.previous_s_bb_time_stamp_us)
    {
        if (g_objs.s_bb_ts_unchanged_counter < TIMESTAMP_UNCHANGED_DEBOUNCE_CYCLES)
        {
            g_objs.s_bb_ts_unchanged_counter++;
        }
    }
    else
    {
        g_objs.s_bb_ts_unchanged_counter = 0U;
    }
    g_objs.previous_s_bb_time_stamp_us = p_input->s_bb_time_stamp_us;

    for (u8 j = 0U; j < OBJS_NUM_REF_TIMESTAMPS; j++)
    {
        bool_T skip_check = FALSE;

        /* Skip check for s_odt_time_stamp_us if it has been unchanged for 3 cycles */
        if ((j == OBJS_S_ODT_TIMESTAMP_US_IDX) && (g_objs.s_odt_ts_unchanged_counter >= TIMESTAMP_UNCHANGED_DEBOUNCE_CYCLES))
        {
            skip_check = TRUE;
        }

        /* Skip check for s_bb_time_stamp_us if it has been unchanged for 3 cycles */
        if ((j == OBJS_S_BB_XX_TIMESTAMP_US_IDX) && (g_objs.s_bb_ts_unchanged_counter >= TIMESTAMP_UNCHANGED_DEBOUNCE_CYCLES))
        {
            skip_check = TRUE;
        }

        if (!skip_check)
        {
            u32 ts_ref_us = ref_timestamp_array[j];
            u32 ts_obj_us = p_input->objects_timestamp_2us * 2U; /* Convert 2us units to us */
            u32 threshold_us = g_objs.config.timestamp_gap_threshold_ms * 1000U; /* Convert ms threshold to us */

            /* Check if the timestamp gap is NOT within the tolerance (considering wrap-around) */
            if (MTLI_MinDeltaU32(ts_ref_us, ts_obj_us) > threshold_us)
            {
                check_failed = TRUE;
                break;
            }
        }
    }

#else
    for (u8 j = 0U; j < OBJS_NUM_REF_TIMESTAMPS; j++)
    {
        u32 ts_ref_us = ref_timestamp_array[j];
        u32 ts_obj_us = p_input->objects_timestamp_2us * 2U; // Convert 2us units to us
        u32 threshold_us = g_objs.config.timestamp_gap_threshold_ms * 1000U; // Convert ms threshold to us

        /* Check if the timestamp gap is NOT within the tolerance (considering wrap-around) */
        /* The check for s_odt_time_stamp_us and s_bb_time_stamp_us is disabled as their values on the BUS are not updated */
        if ((j != OBJS_S_ODT_TIMESTAMP_US_IDX) && (j != OBJS_S_BB_XX_TIMESTAMP_US_IDX) && (MTLI_MinDeltaU32(ts_ref_us, ts_obj_us) > threshold_us))
        {
            check_failed = TRUE;
            break;
        }
    }

#endif

    DebounceCheck(check_failed, &g_objs.ts_tol_deb_cnt, OBJS_TS_TOL_DEBOUNCE_CYCLES, &g_objs.ts_tole_check_fault_flag);
}


/**
 * \brief Implements Check #4: Plausibility check for object orientation.
 *
 * This function checks the case if the object's orientation (theta_deg) is zero, but the angel caculated by relative velocities (rel_vel_x_cmps, rel_vel_y_cmps) is not zero.
 * It sets the object_fusion_error_flag if the above condition is satisfied
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1258}
 * \req{2126_SyERS_OBJS, 84}
 */
static void Check4_OrientationConsistency(const struct OBJS_input_S *p_input)
{
    bool_T check4_failed = FALSE;
    f32 rel_x_cmps = 0.0f;
    f32 rel_y_cmps = 0.0f;
    f32 vel_angle_rad = 0.0f;

    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        if (p_input->objects[i].valid)
        {
            if (MTLI_IsZeroF32(p_input->objects[i].theta_deg))
            {
                // Calculate the angle from relative velocities
                rel_x_cmps = (f32)p_input->objects[i].rel_vel_x_cmps;
                rel_y_cmps = (f32)p_input->objects[i].rel_vel_y_cmps;
                vel_angle_rad = MTLI_Atan2F32Rad(rel_y_cmps, rel_x_cmps);
                
                if (MTLI_IsZeroF32(vel_angle_rad) == FALSE)
                {
                    check4_failed = TRUE;
                     break;
                }
            }
        }
    }

    DebounceCheck(check4_failed, &g_objs.check4_debounce_counter, CHECK4_DEBOUNCE_CYCLES, &g_objs.check4_fault_flag);
}


/**
 * \brief Implements Check #5: Plausibility check for data consistency of invalid objects.
 *
 * This function checks if an object marked as invalid (`valid == FALSE`) has any non-zero data
 * in its other fields. An invalid object is expected to have all its data fields zeroed out.
 * It sets the object_fusion_error_flag (at last) if an inconsistency is detected
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 *
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1259}
 * \req{2126_SyERS_OBJS, 85}
 */
static void Check5_InvalidObjDataConsistency(const struct OBJS_input_S *p_input)
{
    bool_T check5_failed = FALSE;
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++) // Iterate OBJS_MAX_NUM_EXT_DYN times
    {
        if((p_input->objects[i].valid == FALSE) &&
           ((MTLI_IsZeroF32(p_input->objects[i].x_mm) == FALSE) ||
            (MTLI_IsZeroF32(p_input->objects[i].y_mm) == FALSE) ||
            (p_input->objects[i].rel_vel_x_cmps != 0) ||
            (p_input->objects[i].rel_vel_y_cmps != 0) ||
            (MTLI_IsZeroF32(p_input->objects[i].length_mm) == FALSE) ||
            (MTLI_IsZeroF32(p_input->objects[i].width_mm) == FALSE) ||
            (MTLI_IsZeroF32(p_input->objects[i].theta_deg) == FALSE) ||
            (MTLI_IsZeroF32(p_input->objects[i].dead_probability) == FALSE)))
        {
            check5_failed = TRUE;
            break;
        }
    }

    DebounceCheck(check5_failed, &g_objs.check5_debounce_counter, CHECK5_DEBOUNCE_CYCLES, &g_objs.check5_fault_flag);
}

/**
 * \brief Implements Check #7: Plausibility check for object distance error.
 *
 * This function checks if the predicted position of a valid object is too far from its actual position.
 * It calculates the predicted position based on the previous position and relative velocity.
 * It then calculates the distance error percentage and sets the object_fusion_error_flag if the error is too large.
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1261}
 * \req{2126_SyERS_OBJS, 87}
 */
static void Check7_DistanceError(const struct OBJS_input_S *p_input)
{
    bool_T check7_failed = FALSE;
    u8 current_index;
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        if (g_objs.previous_data[i].valid)
        {
            current_index = FindObjectIndexByTrackId(p_input, g_objs.previous_data[i].track_id);
            if (current_index < OBJS_MAX_NUM_EXT_DYN)
            {
                /* Calculate predicted position using previous cycle's data */
                f32 x_mm_predict = g_objs.previous_data[i].x_mm + (((f32)g_objs.previous_data[i].rel_vel_x_cmps) * MTLI_CM_TO_MM_F32 * OBJD_CYCLE_TIME_S);
                f32 y_mm_predict = g_objs.previous_data[i].y_mm + (((f32)g_objs.previous_data[i].rel_vel_y_cmps) * MTLI_CM_TO_MM_F32 * OBJD_CYCLE_TIME_S);

                /* Calculate actual position */
                f32 x_mm_actual = p_input->objects[current_index].x_mm;
                f32 y_mm_actual = p_input->objects[current_index].y_mm;
                
                
                /* Calculate squared distances */
                f32 dist_error_squared = SquarF32(x_mm_predict - x_mm_actual) + SquarF32(y_mm_predict - y_mm_actual);
                f32 dist_actual_squared = SquarF32(x_mm_actual) + SquarF32(y_mm_actual);
                f32 dist_error;
                f32 dist_actual;
                /* Calculate actual distances */
                (void)MTLI_SqrtF32(&dist_error, dist_error_squared);
                (void)MTLI_SqrtF32(&dist_actual, dist_actual_squared);

                if(MTLI_IsZeroF32(dist_actual))
                {
                    /* Division by zero would occur, consider this a failure case. */
                    check7_failed = TRUE;
                }
                else
                {
                    f32 dist_error_percent = (dist_error / dist_actual) * PERCENT_TO_FLOAT_FACTOR;
                    f32 abs_dist_cm = dist_actual * MTLI_MM_TO_CM_F32;

                    for (u8 j = 0U; j < OBJS_CHECK7_MAX_LUT_SIZE; j++)
                    {
                        if (abs_dist_cm > (f32)g_objs.config.check7_dist_axis_cm[j])
                        {
                            if (dist_error_percent > (f32)g_objs.config.check7_error_threshold_pct[j])
                            {
                                check7_failed = TRUE;
                            }
                            /* Since the distance levels are sorted descending, we can break after the first match. */
                            break;
                        }
                    }
                }

                if(check7_failed)
                {
                    break;
                }
            }
        }
    }

    DebounceCheck(check7_failed, &g_objs.check7_debounce_counter, CHECK7_DEBOUNCE_CYCLES, &g_objs.check7_fault_flag);
}

/**
 * \brief Updates the previous object data.
 *
 * This function updates the previous object data based on the current input.
 * It should be called at the end of each cycle after all checks have been performed.
 *
 * \param[in] p_input: Pointer to the input data structure.
 */
static void UpdatePreviousObjectData(const struct OBJS_input_S *p_input)
{
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        g_objs.previous_data[i].x_mm = p_input->objects[i].x_mm;
        g_objs.previous_data[i].y_mm = p_input->objects[i].y_mm;
        g_objs.previous_data[i].rel_vel_x_cmps = p_input->objects[i].rel_vel_x_cmps;
        g_objs.previous_data[i].rel_vel_y_cmps = p_input->objects[i].rel_vel_y_cmps;
        g_objs.previous_data[i].dead_probability = p_input->objects[i].dead_probability;
        g_objs.previous_data[i].track_id = p_input->objects[i].track_id;
        g_objs.previous_data[i].valid = p_input->objects[i].valid;
    }
}


/**
 * \brief Implements Check #8: Plausibility check for object orientation tolerance.
 *
 * This function checks if the object's orientation (theta_deg) is within an acceptable tolerance range by comparing it to the angle derived from its absolute velocities.
 * It sets the object_fusion_error_flag if the orientation tolerance is exceeded
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1262}
 * \req{2126_SyERS_OBJS, 88}
 */
static void Check8_OrientationTolerance(const struct OBJS_input_S *p_input)
{
    bool_T check8_failed = FALSE;

    if(p_input->host_veh_long_spd_cmps > (f32)g_objs.config.check8_stat_ego_spd_thr_cmps)
    {
        for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
        {
            if (p_input->objects[i].valid)
            {
                f32 abs_x_cmps;
                f32 abs_y_cmps;

                CalculateAbsoluteVelocities(&p_input->objects[i],
                                            p_input->host_veh_long_spd_cmps,
                                            p_input->host_yaw_rate_rad_s,
                                            &abs_x_cmps,
                                            &abs_y_cmps);

                /* Process object only if its absolute speed is above the stationary threshold */
                f32 abs_speed_sq_cmps = SquarF32(abs_x_cmps) + SquarF32(abs_y_cmps);
                
                if (abs_speed_sq_cmps >= SquarF32((f32)g_objs.config.check8_stat_abs_spd_thr_cmps))
                {
                    bool_T perform_check = FALSE;

                    /* Only perform check for objects within the lateral distance threshold */
                    if (MTLI_AbsF32Inl(p_input->objects[i].y_mm) <= (f32)g_objs.config.check8_lateral_dist_threshold_mm)
                    {
                        f32 abs_dist_cm_squared = SquarF32(p_input->objects[i].x_mm * MTLI_MM_TO_CM_F32) + SquarF32(p_input->objects[i].y_mm * MTLI_MM_TO_CM_F32);

                        /* Forward objects (within configured distance) */
                        if (p_input->objects[i].x_mm >= 0.0f)
                        {
                            f32 forward_dist_threshold_mm = p_input->host_veh_long_spd_cmps * MTLI_CM_TO_MM_F32 * (f32)g_objs.config.ttc_ms * MTLI_MSEC_TO_SEC_F32;
                            if ((abs_dist_cm_squared < SquarF32((f32)g_objs.config.ahead_abs_dist_threshold_cm)) &&
                                (p_input->objects[i].x_mm < forward_dist_threshold_mm))
                            {
                                perform_check = TRUE;
                            }
                        }
                        /* Rear objects (within configured distance and rel_vel_x > threshold) */
                        else
                        {
                            f32 rear_dist_threshold_mm = (p_input->host_veh_long_spd_cmps - g_objs.config.max_rear_obj_speed_cmps) * MTLI_CM_TO_MM_F32 * (f32)g_objs.config.ttc_ms * MTLI_MSEC_TO_SEC_F32;
                            if ((abs_dist_cm_squared < SquarF32((f32)g_objs.config.behind_abs_dist_threshold_cm)) &&
                                (p_input->objects[i].x_mm > rear_dist_threshold_mm))
                            {
                                perform_check = TRUE;
                            }
                        }
                    }

                    if (perform_check)
                    {
                        f32 abs_speed_cmps;
                        f32 dynamic_tolerance_deg;
                        f32 abs_vel_angle_rad;
                        f32 current_abs_vel_angle_deg;
                        f32 filtered_abs_vel_angle_deg;
                        f32 orientation_difference;
                        f32 normalized_theta_deg;

                        (void)MTLI_SqrtF32(&abs_speed_cmps, abs_speed_sq_cmps);

                        dynamic_tolerance_deg = MTLI_LookUpF32Inl(
                            abs_speed_cmps,
                            g_objs.config.check8_speed_axis_cmps,
                            g_objs.config.check8_tolerance_axis_deg,
                            OBJS_CHECK8_MAX_LUT_SIZE
                        );

                        abs_vel_angle_rad = MTLI_Atan2F32Rad(abs_y_cmps, abs_x_cmps);
                        current_abs_vel_angle_deg = MTLI_ConvRadTo180Deg(abs_vel_angle_rad); /* [-180, 180) */

                        /* Apply a first-order low-pass filter to the calculated angle to smooth out noise. */
                        /* The filter state is stored in g_objs.check8_abs_vel_angle_deg[i]. */
                        f32 previous_filtered_angle_deg = g_objs.check8_abs_vel_angle_deg[i];

                        /* Calculate the shortest angle difference to handle wrap-around at +/-180 degrees. */
                        f32 angle_diff = current_abs_vel_angle_deg - previous_filtered_angle_deg;
                        if (angle_diff > HALF_CIRCLE_DEG)
                        {
                            angle_diff -= FULL_CIRCLE_DEG;
                        }
                        if (angle_diff < -HALF_CIRCLE_DEG)
                        {
                            angle_diff += FULL_CIRCLE_DEG;
                        }

                        /* Apply the filter formula. */
                        filtered_abs_vel_angle_deg = previous_filtered_angle_deg + (g_objs.config.check8_angle_filter_alpha * angle_diff);

                        /* Normalize the filtered angle back to the [-180, 180) range. */
                        if (filtered_abs_vel_angle_deg > HALF_CIRCLE_DEG)
                        {
                            filtered_abs_vel_angle_deg -= FULL_CIRCLE_DEG;
                        }
                        if (filtered_abs_vel_angle_deg < -HALF_CIRCLE_DEG)
                        {
                            filtered_abs_vel_angle_deg += FULL_CIRCLE_DEG;
                        }

                        g_objs.check8_abs_vel_angle_deg[i] = filtered_abs_vel_angle_deg;

                        normalized_theta_deg = p_input->objects[i].theta_deg;

                        /* Normalize theta_deg from [0, 360) to [-180, 180) to match abs_vel_angle_deg's range */
                        if (normalized_theta_deg >= HALF_CIRCLE_DEG)
                        {
                            normalized_theta_deg -= FULL_CIRCLE_DEG;
                        }

                        /* Calculate the shortest undirected angle difference */
                        orientation_difference = MTLI_AbsF32Inl(normalized_theta_deg - filtered_abs_vel_angle_deg);
                        if (orientation_difference > HALF_CIRCLE_DEG)
                        {
                            orientation_difference = FULL_CIRCLE_DEG - orientation_difference;
                        }
                        if (orientation_difference > QUARTER_CIRCLE_DEG)
                        {
                            orientation_difference = HALF_CIRCLE_DEG - orientation_difference;
                        }

                        /* Check if the orientation difference exceeds the dynamic threshold */
                        if (orientation_difference > dynamic_tolerance_deg)
                        {
                            check8_failed = TRUE;
                            break;
                        }
                    }
                }
            }
            else
            {
                /* Object is invalid, reset the filter state for this slot. */
                g_objs.check8_abs_vel_angle_deg[i] = 0.0f;
            }
        }
    }
    else
    {
        for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
        {
            g_objs.check8_abs_vel_angle_deg[i] = 0.0f;
        }
    }

    DebounceCheck(check8_failed, &g_objs.check8_debounce_counter, CHECK8_DEBOUNCE_CYCLES, &g_objs.check8_fault_flag);
}



/**
 * \brief Implements Check #9: Plausibility check for object distance range.
 *
 * This function checks if the distance of a valid object is within the allowed range.
 * It calculates the absolute distance (abs_dist_cm) from the object's x_mm and y_mm.
 * It sets the object_fusion_error_flag if the distance is out of range
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1246}
 * \req{2126_SyERS_OBJS, 89}
 */
static void Check9_DistanceRange(const struct OBJS_input_S *p_input)
{
    bool_T check9_failed = FALSE;
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        if (p_input->objects[i].valid)
        {
            // Calculate absolute distance in cm
            f32 abs_dist_cm_squared = SquarF32(p_input->objects[i].x_mm * MTLI_MM_TO_CM_F32) + SquarF32(p_input->objects[i].y_mm * MTLI_MM_TO_CM_F32);
            
            // Check if distance is out of range (using squared values)
            f32 min_distance_cm_squared = SquarF32((f32)g_objs.config.min_distance_cm);
            f32 max_distance_cm_squared = SquarF32((f32)g_objs.config.max_distance_cm);

            if ((abs_dist_cm_squared < min_distance_cm_squared) || (abs_dist_cm_squared > max_distance_cm_squared))
            {
                check9_failed = TRUE;
                break;
            }
        }
    }

    DebounceCheck(check9_failed, &g_objs.check9_debounce_counter, CHECK9_DEBOUNCE_CYCLES, &g_objs.check9_fault_flag);
}


/**
 * \brief Implements Check #10: Plausibility check for object length and width ranges.
 *
 * This function checks if the length and width of a valid object are within the configured ranges.
 * It sets the object_fusion_error_flag if the length or width is out of range
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1247}
 * \req{2126_SyERS_OBJS, 90}
 */
static void Check10_ObjectDimensions(const struct OBJS_input_S *p_input)
{
    bool_T check10_failed = FALSE;
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        if (p_input->objects[i].valid)
        {
            bool_T perform_check = FALSE;

            f32 abs_dist_cm_squared = SquarF32(p_input->objects[i].x_mm * MTLI_MM_TO_CM_F32) + SquarF32(p_input->objects[i].y_mm * MTLI_MM_TO_CM_F32);

            /* Forward objects (within configured distance) */
            if (p_input->objects[i].x_mm >= 0.0f)
            {
                if(abs_dist_cm_squared < SquarF32((f32)g_objs.config.ahead_abs_dist_threshold_cm))
                {
                    perform_check = TRUE;
                }
            }
            /* Rear objects (within configured distance) */
            else
            {
                if(abs_dist_cm_squared < SquarF32((f32)g_objs.config.behind_abs_dist_threshold_cm))
                {
                    perform_check = TRUE;
                }
            }
 
            if (perform_check)
            {
                f32 length_cm = p_input->objects[i].length_mm * MTLI_MM_TO_CM_F32;
                f32 width_cm = p_input->objects[i].width_mm * MTLI_MM_TO_CM_F32;

                // Check if length is out of range
                if ((length_cm < (f32)g_objs.config.min_length_cm) ||
                    (length_cm > (f32)g_objs.config.max_length_cm) ||
                    (width_cm < (f32)g_objs.config.min_width_cm) ||
                    (width_cm > (f32)g_objs.config.max_width_cm))
                {
                    check10_failed = TRUE;
                    break;
                }
            }
        }
    }

    DebounceCheck(check10_failed, &g_objs.check10_debounce_counter, CHECK10_DEBOUNCE_CYCLES, &g_objs.check10_fault_flag);
}

/**
 * \brief Implements Check #11: Plausibility check for object absolute speed.
 *
 * This function checks if the absolute speed of a valid object exceeds the configured maximum.
 * It calculates the absolute speed based on the object's relative velocity, host vehicle speed,
 * yaw rate, and distance (implicitly handled by CalculateAbsoluteVelocities).
 * It sets the object_fusion_error_flag if the absolute speed is out of range
 * for a certain number of cycles (debounce time).
 *
 * \param[in] p_input: Pointer to the input data structure.
 * 
 * \requirements
 * \req{2124_TechnicalSafetyConcept_NOP_DAS, SyAD_1248}
 * \req{2126_SyERS_OBJS, 91}
 */
static void Check11_ObjectSpeed(const struct OBJS_input_S *p_input)
{
    bool_T check11_failed = FALSE;
    for (u8 i = 0U; i < OBJS_MAX_NUM_EXT_DYN; i++)
    {
        if (p_input->objects[i].valid)
        {
            f32 abs_dist_cm_squared = SquarF32(p_input->objects[i].x_mm * MTLI_MM_TO_CM_F32) + SquarF32(p_input->objects[i].y_mm * MTLI_MM_TO_CM_F32);

            /* Only check speed for objects within a certain distance */
            if (abs_dist_cm_squared < SquarF32((f32)g_objs.config.check11_dist_threshold_cm))
            {
                f32 abs_x_cmps;
                f32 abs_y_cmps;

                // Calculate absolute velocities using the helper function
                CalculateAbsoluteVelocities(&p_input->objects[i],
                                            p_input->host_veh_long_spd_cmps,
                                            p_input->host_yaw_rate_rad_s,
                                            &abs_x_cmps,
                                            &abs_y_cmps);

                // Calculate absolute object speed in cm/s (squared)
                f32 abs_obj_speed_squared = SquarF32(abs_x_cmps) + SquarF32(abs_y_cmps);

                // Check if absolute speed exceeds the maximum allowed speed (using squared values)
                if (abs_obj_speed_squared > SquarF32((f32)g_objs.config.max_abs_obj_speed_cmps))
                {
                    check11_failed = TRUE;
                    break;
                }
            }
        }
    }
    
    DebounceCheck(check11_failed, &g_objs.check11_debounce_counter, CHECK11_DEBOUNCE_CYCLES, &g_objs.check11_fault_flag);
}

/**
 * \brief Implements Check #13: Plausibility check for mismatch between FrontCV and OBJD detections.
 *
 * This function checks for a scenario where the FrontCV system (via fcv_objects) detects
 * multiple, stable close-range cars or trucks, but the OBJD reports no valid objects in the front.
 *
 * The check fails if:
 * 1. FrontCV reports more than 2 front CAR or TRUCK objects for at least 500ms
 * 2. AND OBJD reports no valid objects with a positive longitudinal distance.
 *
 * The final fault flag is debounced over 6 cycles (240ms).
 *
 * \param[in] p_input: Pointer to the input data structure.
 *
 */
static void Check13_FrontCvObjdMismatch(const struct OBJS_input_S *p_input)
{
    bool_T check13_failed         = FALSE;
    bool_T front_cv_condition_met = FALSE;
    bool_T objd_condition_met     = FALSE;
    bool_T objd_sees_front_object = FALSE;
    u8 stable_fcv_count           = 0U;
    /* Buffer to build the state for the current cycle. */
    struct check13_fcv_state_S current_fcv_states[OBJS_MAX_NUM_FCV] = {0};
    u8 current_state_idx = 0U;

    for (u8 i = 0U; i < OBJS_MAX_NUM_FCV; i++)
    {
        if (p_input->fcv_objects[i].obj_id != 0U)
        {
            /* Search for the object in the previous cycle's state list. */
            u8 prev_state_idx = FindFcvObjectIndex(p_input->fcv_objects[i].obj_id);
            u8 current_debounce_count = 1U;
            /* If object existed in the previous cycle, increment its counter. */
            if (prev_state_idx < OBJS_MAX_NUM_FCV)
            {
                current_debounce_count = g_objs.check13_fcv_states[prev_state_idx].debounce_counter;
                if (current_debounce_count < CHECK13_FCV_ID_DEBOUNCE_CYCLES)
                {
                    current_debounce_count++;
                }
            }

            /* Store the updated state for the current cycle. */
            current_fcv_states[current_state_idx].obj_id = p_input->fcv_objects[i].obj_id;
            current_fcv_states[current_state_idx].debounce_counter = current_debounce_count;

            /* If ID is stable, check its attributes */
            if (current_debounce_count >= CHECK13_FCV_ID_DEBOUNCE_CYCLES)
            {
                if (((p_input->fcv_objects[i].obj_object_class == FCV_CLASS_CAR) ||
                     (p_input->fcv_objects[i].obj_object_class == FCV_CLASS_TRUCK)) &&
                    ((p_input->fcv_objects[i].obj_long_distance_cm >= CHECK13_FCV_MIN_LONG_DIST_CM) &&
                     (p_input->fcv_objects[i].obj_long_distance_cm <= CHECK13_FCV_MAX_LONG_DIST_CM) &&
                     (p_input->fcv_objects[i].obj_lat_distance_cm >= CHECK13_FCV_MIN_LAT_DIST_CM) &&
                     (p_input->fcv_objects[i].obj_lat_distance_cm <= CHECK13_FCV_MAX_LAT_DIST_CM) &&
                     (p_input->fcv_objects[i].obj_abs_long_velocity_cmps > CHECK13_FCV_MAX_ABS_LONG_VELOCITY_CMPS)))
                {
                    stable_fcv_count++;
                }
            }
            current_state_idx++;
        }
    }

    /* Update the global state with the current cycle's state, to be used as the "previous state" in the next cycle. */
    for (u8 i = 0U; i < OBJS_MAX_NUM_FCV; i++)
    {
        g_objs.check13_fcv_states[i] = current_fcv_states[i];
    }

    if (stable_fcv_count >= CHECK13_FCV_MIN_OBJ_COUNT)
    {
        front_cv_condition_met = TRUE;
    }

    for (u8 j = 0U; j < OBJS_MAX_NUM_EXT_DYN; j++)
    {
        if ((p_input->objects[j].valid == TRUE) && (p_input->objects[j].x_mm >= 0.0F))
        {
            /* Found a valid object in front of the host vehicle */
            objd_sees_front_object = TRUE;
            break;
        }
    }

    if (objd_sees_front_object == FALSE)
    {
        objd_condition_met = TRUE;
    }

    /* Final check: both conditions must be true for the check to fail */
    if ((front_cv_condition_met == TRUE) && (objd_condition_met == TRUE))
    {
        check13_failed = TRUE;
    }

    DebounceCheck(check13_failed, &g_objs.check13_debounce_counter, CHECK13_DEBOUNCE_CYCLES, &g_objs.check13_fault_flag);
}

static void Process(const struct OBJS_input_S *p_input, struct OBJS_output_S *p_output)
{
    Check4_OrientationConsistency(p_input);
    Check5_InvalidObjDataConsistency(p_input);
    Check7_DistanceError(p_input);
    Check8_OrientationTolerance(p_input);
    Check9_DistanceRange(p_input);
    Check10_ObjectDimensions(p_input);
    Check11_ObjectSpeed(p_input);
    Check13_FrontCvObjdMismatch(p_input);
    TimestampRefreshCheck(p_input);
    TimestampToleranceCheck(p_input);
    UpdatePreviousObjectData(p_input);

    // Set the error flag based on the fault flags
    if ((g_objs.check4_fault_flag) ||
        (g_objs.check5_fault_flag) ||
        (g_objs.check7_fault_flag) ||
        (g_objs.check8_fault_flag) ||
        (g_objs.check9_fault_flag) ||
        (g_objs.check10_fault_flag) ||
        (g_objs.check11_fault_flag) ||
        (g_objs.check13_fault_flag) ||
        (g_objs.ts_ref_check_fault_flag) ||
        (g_objs.ts_tole_check_fault_flag))
    {
        p_output->object_fusion_error_flag = TRUE;
    }
    else
    {
        p_output->object_fusion_error_flag = FALSE;
    }

}


/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
void OBJS_Init(void)
{
    /* Reset the worker configurations if were set. */
    g_objs.config_is_set = FALSE;

    /* Initialize worker internal data related to FAEB */
    g_objs.status = OBJS_SC_ERROR;
    g_objs.error  = OBJS_EC_SETUP_INCOMPLETE;

    /* Initialize all fault flags to FALSE */
    g_objs.check4_fault_flag = FALSE;
    g_objs.check5_fault_flag = FALSE;
    g_objs.check7_fault_flag = FALSE;
    g_objs.check8_fault_flag = FALSE;
    g_objs.check9_fault_flag = FALSE;
    g_objs.check10_fault_flag = FALSE;
    g_objs.check11_fault_flag = FALSE;
    g_objs.check13_fault_flag = FALSE;
    g_objs.ts_ref_check_fault_flag = FALSE;
    g_objs.ts_tole_check_fault_flag = FALSE;

    /* Initialize timestamp state variables */
    g_objs.previous_s_odt_time_stamp_us = 0U;
    g_objs.s_odt_ts_unchanged_counter = 0U;
    g_objs.previous_s_bb_time_stamp_us = 0U;
    g_objs.s_bb_ts_unchanged_counter = 0U;

    for (u8 i = 0U; i < OBJS_MAX_NUM_FCV; i++)
    {
        g_objs.check13_fcv_states[i].obj_id = 0U;
        g_objs.check13_fcv_states[i].debounce_counter = 0U;
    }
}

void OBJS_GetConfig(struct OBJS_cfg_S *p_config)
{
    if (NULL != p_config)
    {
        if (g_objs.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_objs.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XOBJS_ERRT(FALSE, ERRT_HIGH);
    }
}

bool_T OBJS_SetConfig(const struct OBJS_cfg_S *p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        if (IsConfigObjsValid(p_config))
        {
            g_objs.config        = *p_config;
            g_objs.config_is_set = TRUE;
            config_valid         = TRUE;
        }
    }
    else
    {
        XOBJS_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

void OBJS_Reset(void)
{
    if (g_objs.config_is_set)
    {
        g_objs.status = OBJS_SC_STANDBY;
        g_objs.error  = OBJS_EC_NONE;
    }
    else
    {
        g_objs.status = OBJS_SC_ERROR;
        g_objs.error  = OBJS_EC_CONFIG_INVALID;
    }
}

/* OBJS main functions shall be called each 40ms as it monitors 40ms task OBJS */
void OBJS_Update(const struct OBJS_input_S *input, struct OBJS_output_S *output)
{
    if (OBJS_SC_STANDBY == g_objs.status)
    {
        if (NULL != output)
        {
            g_objs.status = OBJS_SC_UPDATING;
            Process(input, output); // Pass output by pointer
            g_objs.status = OBJS_SC_STANDBY;
        }
        else
        {
            g_objs.error  = OBJS_EC_OUTPUT_NULL;
            g_objs.status = OBJS_SC_ERROR;
            XOBJS_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        /* keep old error code */
    }
}

enum OBJS_status_code_E OBJS_GetState(void)
{
    return g_objs.status;
}

enum OBJS_error_code_E OBJS_GetError(void)
{
    enum OBJS_error_code_E ret_val = g_objs.error;

    if (OBJS_SC_ERROR != g_objs.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_objs.error = OBJS_EC_NONE;
    }

    return ret_val;
}

void OBJS_GetDebugData(struct OBJS_dbg_data_S *p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        p_dbg_data->check4_fault_flag = g_objs.check4_fault_flag;
        p_dbg_data->check5_fault_flag = g_objs.check5_fault_flag;
        p_dbg_data->check7_fault_flag = g_objs.check7_fault_flag;
        p_dbg_data->check8_fault_flag = g_objs.check8_fault_flag;
        p_dbg_data->check9_fault_flag = g_objs.check9_fault_flag;
        p_dbg_data->check10_fault_flag = g_objs.check10_fault_flag;
        p_dbg_data->check11_fault_flag = g_objs.check11_fault_flag;
        p_dbg_data->check13_fault_flag = g_objs.check13_fault_flag;
        p_dbg_data->ts_ref_check_fault_flag = g_objs.ts_ref_check_fault_flag;
        p_dbg_data->ts_tole_check_fault_flag = g_objs.ts_tole_check_fault_flag;
        p_dbg_data->config_is_set = g_objs.config_is_set;

        p_dbg_data->check4_debounce_counter = g_objs.check4_debounce_counter;
        p_dbg_data->check5_debounce_counter = g_objs.check5_debounce_counter;
        p_dbg_data->check7_debounce_counter = g_objs.check7_debounce_counter;
        p_dbg_data->check8_debounce_counter = g_objs.check8_debounce_counter;
        p_dbg_data->check9_debounce_counter = g_objs.check9_debounce_counter;
        p_dbg_data->check10_debounce_counter = g_objs.check10_debounce_counter;
        p_dbg_data->check11_debounce_counter = g_objs.check11_debounce_counter;
        p_dbg_data->check13_debounce_counter = g_objs.check13_debounce_counter;
        p_dbg_data->ts_ref_deb_cnt = g_objs.ts_ref_deb_cnt;
        p_dbg_data->ts_tol_deb_cnt = g_objs.ts_tol_deb_cnt;
        for(u8 i=0; i < OBJS_MAX_NUM_EXT_DYN; i++)
        {
            p_dbg_data->check8_abs_vel_angle_deg[i] = g_objs.check8_abs_vel_angle_deg[i];
        }
    }
}
