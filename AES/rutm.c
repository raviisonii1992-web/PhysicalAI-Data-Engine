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

/** \file rutm.h
 * \ingroup rutm
 * \brief RUTM Definitions
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "dassert.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"

#include "tmp_pdf.h"                             /* Project definitions       */
/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "rutm.h"
/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/


/**
* \addtogroup rutm
* \{
*/

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/** Maximum runtime summation, in 1us resolution. */
#define MAX_SUM_RUNTIME 0xFFFEFFFFU
/** Threshold for calculating average value of a runtime measurement */
#define COUNT_THRESHOLD 10
/** Maximum value of the runtime counter. */
#ifdef XRUTM_MAX_CNT_VALUE
#define MAX_CNT_VALUE XRUTM_MAX_CNT_VALUE
#else
#define MAX_CNT_VALUE U32_MAX
#endif /* XRUTM_MAX_CNT_VALUE */

/** Value used to set the resolution of the runtime counter in microseconds per tick. */
#ifdef XRUTM_RES_TCNT_US
#define RES_TCNT_US   XRUTM_RES_TCNT_US
#else
#define RES_TCNT_US   2
#endif /* XRUTM_RES_TCNT_US */

/** Macro for Disabling Interrupts */
#ifdef XRUTM_DISABLE_INTERRUPTS
#define RTM_DISABLE_INTERRUPTS   XRUTM_DISABLE_INTERRUPTS
#else
#define RTM_DISABLE_INTERRUPTS   _DISABLE_INTERRUPTS()
#endif /* XRUTM_DISABLE_INTERRUPTS */

/** Macro for Enabling Interrupts */
#ifdef XRUTM_ENABLE_INTERRUPTS
#define RTM_ENABLE_INTERRUPTS    XRUTM_ENABLE_INTERRUPTS
#else
#define RTM_ENABLE_INTERRUPTS    _ENABLE_INTERRUPTS()
#endif /* XRUTM_ENABLE_INTERRUPTS */

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
 * Structure to store data of each runtime job
 */
struct job_data_S
{
    /** start time of the measurement */
    u32 starttime;
    /** restart time of the measurement */
    u32 restarttime;
    /** suspended time of the measurement */
    u32 suspended_runtime;
    /** previous measured time, used in average calculations */
    u32 previoustime;
    /** total runtime in 1us resolution used for average calculation */
    u32 run_sum_1us;
    /** total calltime in 1us resolution used for average calculation  */
    u32 call_sum_1us;
    /** number of runtime-measurements that were done used for average calculation  */
    u16 run_cnt;
    /** number of calltime-measurements that were done used for average calculation  */
    u16 call_cnt;
    /** first call boolean value, used in average calculations */
    bool_T first_call;
    /** Configuration of disabling interrupts during measurements for each JobID */
    bool_T disable_interrupt;
    /** Flags used to protect Start & Stop functions from being reentered with the same JobID.  */
    enum RUTM_measurement_state_E measurement_state;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

static struct job_data_S g_internal_jobs[XRUTM_RUNTIME_SIZE];
static struct RUTM_runtime_period_S g_internal_jobs_period[XRUTM_RUNTIME_SIZE];


/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/
struct RUTM_runtime_S RUTM_runtime[XRUTM_RUNTIME_SIZE];
/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void UpdateTime(enum XRUTM_runtime_jobs_E job, u32 endtime);
static void InitSingle(enum XRUTM_runtime_jobs_E job);
static u32 GetRuntime(u32 start, u32 end);
static u32 GetAverage(u32 *p_sum, u16 *p_cnt, u32 runtimeval, u32 averageval);
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/


/**
 * Update an entry of the array that stores the runtime measurement results.
 *
 * \param[in] job     Index of the array entry to update.
 * \param[in] endtime New runtime value to enter.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1392}
 * \req{SwDD_SUPP, 1393}
 * \req{SwDD_SUPP, 1394}
 * \verification
 * \vsoft
 */
static void UpdateTime(enum XRUTM_runtime_jobs_E job, u32 endtime)
{
    u32 ave_val, measuredtime, deltatime;

    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    /** Calculate runtime */
    measuredtime = GetRuntime(g_internal_jobs[job].restarttime, endtime);
    if (g_internal_jobs[job].suspended_runtime > 0)
    {
        measuredtime += g_internal_jobs[job].suspended_runtime;
        g_internal_jobs[job].suspended_runtime = 0;
    }
    /** Convert Resolution of the TCNT to 1us                             */
    XRUTM_ASSERT(measuredtime <= (measuredtime * RES_TCNT_US)); /* overrun?   */
    measuredtime *= RES_TCNT_US;
    /** Enter the current job runtime                                     */
    RUTM_runtime[job].runtime.current  = measuredtime;
    /** If the current runtime is smaller than min, then update min       */
    if (measuredtime < RUTM_runtime[job].runtime.min)
    {
        RUTM_runtime[job].runtime.min = measuredtime;
    }
    /** If the current runtime is bigger than max, then update max        */
    if (measuredtime > RUTM_runtime[job].runtime.max)
    {
        RUTM_runtime[job].runtime.max = measuredtime;
    }
    /** Calculate average value (if required)                             */
    ave_val = GetAverage(&g_internal_jobs[job].run_sum_1us, &g_internal_jobs[job].run_cnt, measuredtime,
                                             RUTM_runtime[job].runtime.ave);
    RUTM_runtime[job].runtime.ave = ave_val;
    RUTM_runtime[job].runtime.counts++;
    /** Calculate calltime */
    if (g_internal_jobs[job].first_call == FALSE)
    {
        /** Calculate runtime */
        deltatime = GetRuntime(g_internal_jobs[job].previoustime, g_internal_jobs[job].starttime);
        /** Convert Resolution of the TCNT to 1us                         */
        deltatime *= RES_TCNT_US;
        /** Enter the current job runtime                                 */
        RUTM_runtime[job].calltime.current = deltatime;
        /** If the current runtime is smaller than min, then update min   */
        if (deltatime < RUTM_runtime[job].calltime.min)
        {
            RUTM_runtime[job].calltime.min = deltatime;
        }
        /** If the current runtime is bigger than max, then update max    */
        if (deltatime > RUTM_runtime[job].calltime.max)
        {
            RUTM_runtime[job].calltime.max = deltatime;
        }
        /** Calculate average value (if required)                         */
        ave_val = GetAverage(&g_internal_jobs[job].call_sum_1us, &g_internal_jobs[job].call_cnt, deltatime,
                                            RUTM_runtime[job].calltime.ave);
        RUTM_runtime[job].calltime.ave = ave_val;
        RUTM_runtime[job].calltime.counts++;
    }
    g_internal_jobs[job].previoustime = g_internal_jobs[job].starttime;
    g_internal_jobs[job].first_call = FALSE;
}

/**
 * Initialization of the RUTM_runtime structure and internal structures
 *
 * \param[in] job     Index of the array entry to update.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1395}
 * \verification
 * \vsoft
 */
static void InitSingle(enum XRUTM_runtime_jobs_E job)
{
    if(job < XRUTM_RUNTIME_SIZE)
    {
        RUTM_runtime[job].runtime.current       = 0;
        RUTM_runtime[job].calltime.current      = 0;
        RUTM_runtime[job].runtime.min = U32_MAX;
        RUTM_runtime[job].calltime.min          = U32_MAX;
        RUTM_runtime[job].runtime.max           = 0;
        RUTM_runtime[job].calltime.max          = 0;
        RUTM_runtime[job].runtime.ave           = 0;
        RUTM_runtime[job].calltime.ave          = 0;
        RUTM_runtime[job].runtime.counts        = 0;
        RUTM_runtime[job].calltime.counts       = 0;
        g_internal_jobs[job].run_cnt            = 0;
        g_internal_jobs[job].call_cnt           = 0;
        g_internal_jobs[job].run_sum_1us        = 0;
        g_internal_jobs[job].call_sum_1us       = 0;
        g_internal_jobs[job].previoustime       = 0;
        g_internal_jobs[job].first_call         = TRUE;
        g_internal_jobs[job].disable_interrupt  = FALSE;
        g_internal_jobs[job].suspended_runtime  = 0;
        g_internal_jobs[job].restarttime        = 0;
        g_internal_jobs[job].starttime          = 0;
        g_internal_jobs[job].measurement_state  = RUTM_MEASURE_STOPPED;
    }
}

/**
 * Calculates the runtime of the job
 *
 * \param[in] start     start runtime value.
 * \param[in] end       end runtime value.
 * \return    runtime result
 * \requirements
 * \req{SwDD_SUPP, 1392}
 * \req{SwDD_SUPP, 1393}
 * \verification
 * \vsoft
 */
static u32 GetRuntime(u32 start, u32 end)
{
    u32 result;
    if (end < start)
    {
        result = (MAX_CNT_VALUE - start) + end + 1;
    }
    else
    {
        result  = end - start;
    }
    return result;
}

/**
 * Calculates the average runtime of the job
 *
 * \param[in/out]   p_sum      pointer to the total time.
 * \param[in/out]   p_cnt      pointer to the number of measurements.
 * \param[in]       runtimeval previous runtime value.
 * \param[in]       averageval previous average value.
 * \return          average result
 * \requirements
 * \req{SwDD_SUPP, 1403}
 * \req{SwDD_SUPP, 1404}
 * \verification
 * \vsoft
 */
static u32 GetAverage(u32 *p_sum, u16 *p_cnt, u32 runtimeval, u32 averageval)
{
    u32 average;
    if ( ((*p_sum) > MAX_SUM_RUNTIME) ||
         ((*p_cnt) > (U16_MAX - COUNT_THRESHOLD)) )
    {
        (*p_sum) = averageval;
        (*p_cnt) = 1;
    }
    (*p_sum) += runtimeval;
    (*p_cnt)++;
    average = ((*p_sum) / (*p_cnt));
    return average;
}
/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * Initialize the array that stores the runtime measurement results.
 *
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1395}
 * \verification
 * \vsoft
 */
void RUTM_Init(void)
{
    u8 count;

    for (count = 0; count < XRUTM_RUNTIME_SIZE; count++)
    {
        InitSingle((enum XRUTM_runtime_jobs_E)count);
        // Init g_internal_jobs_period:
        g_internal_jobs_period[count].start = 0;
        g_internal_jobs_period[count].stop = 0;
    }
}

/**
 * Initialize a single array of the runtime measurement results.
 *
 * \param[in] job   Index of the measurement task.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1395}
 * \verification
 * \vsoft
 */
void RUTM_InitSingle(enum XRUTM_runtime_jobs_E job)
{
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);
    InitSingle(job);
}

/**
 *  Change default settings of not disabling interrupts during a measurement cycle
 *
 * \param[in] job   Index of the measurement task.
 *
 * \details  The function sets the configuration of the given measurement job in the way
 *           that interrupts are disabled during the measurement cycle (between RUTM_StartMeasurement()
 *           and RUTM_StopMeasurement()). By default interrupts are enabled during measurements. If the user
 *           wants to change this behavior for the particular measurement job he/she needs to call this function
 *           at initialization phase.
 *           REMARK: Configuration cannot be changed in the middle of measurement cycle. Call this function after
 *           RUTM_Init() and before RUTM_StartMeasurement()
 *
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1392}
 * \req{SwDD_SUPP, 1393}
 * \verification
 * \vsoft
 */
void RUTM_SetDisableInterrupts(enum XRUTM_runtime_jobs_E job)
{
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    /* only if the proper jobID and measurement has not been started yet for that jobID */
    /* preventing from changing interrupts configuration in the middle of measurement cycle */
    if (g_internal_jobs[job].measurement_state == RUTM_MEASURE_STOPPED)
    {
        /* set disabling interrupt flag for the particular JobID */
        g_internal_jobs[job].disable_interrupt = TRUE;
    }
}

/**
 * Start a runtime measurement.\n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * \param[in] job   Index of the array entry to update.
 * \details  The function uses a kind of stack to store the start points
 *           of a measurement. Each call to StartMeasurement pushes
 *           the current time to this stack.
 *           A call to Measure pops one stack entry,
 *           calculates the difference to the current time and calls
 *           UpdateTime to store the runtime of a job.
 *           If default configuration changed the interrupts will be disabled during the measurement.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1396}
 * \verification
 * \vsoft
 */
void RUTM_StartMeasurement(enum XRUTM_runtime_jobs_E job)
{
    /** The nesting level of runtime measurements shall not exceed its limit. */
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);
    /** The measurement should not start a Second time before ending the First (interrupt fired ?)*/
    XRUTM_ASSERT(g_internal_jobs[job].measurement_state == RUTM_MEASURE_STOPPED);

    if (TRUE == g_internal_jobs[job].disable_interrupt)
    {
        /* Disable interrupts if configured for the given JobID */
        RTM_DISABLE_INTERRUPTS;
    }
    g_internal_jobs[job].measurement_state = RUTM_MEASURE_RUNNING;
    g_internal_jobs[job].starttime = XRUTM_CaptureTimeCnt();
    g_internal_jobs[job].restarttime = g_internal_jobs[job].starttime;
}

/**
 * Resumes a currently suspended runtime measurement job. \n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * \param[in] job the job id to be resumed.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1399}
 * \verification
 * \vsoft
 */
void RUTM_ResumeMeasurement(enum XRUTM_runtime_jobs_E job)
{
    /** The nesting level of runtime measurements shall not exceed its limit. */
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    XRUTM_ASSERT(g_internal_jobs[job].measurement_state == RUTM_MEASURE_SUSPENDED);

    if (TRUE == g_internal_jobs[job].disable_interrupt)
    {
        /* Disable interrupts if configured for the given JobID */
        RTM_DISABLE_INTERRUPTS;
    }
    g_internal_jobs[job].measurement_state = RUTM_MEASURE_RUNNING;
    g_internal_jobs[job].restarttime = XRUTM_CaptureTimeCnt();
}

/**
 * Suspends a currently running runtime measurement job. \n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * \param[in] job the job id to be suspended.
 *
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1398}
 * \verification
 * \vsoft
 */
void RUTM_SuspendMeasurement(enum XRUTM_runtime_jobs_E job)
{
    u32 end = XRUTM_CaptureTimeCnt();

    /** The nesting level of runtime measurements shall not exceed its limit. */
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    XRUTM_ASSERT(g_internal_jobs[job].measurement_state == RUTM_MEASURE_RUNNING);

    g_internal_jobs[job].suspended_runtime += GetRuntime(g_internal_jobs[job].restarttime, end);
    g_internal_jobs[job].measurement_state = RUTM_MEASURE_SUSPENDED;
    if (TRUE == g_internal_jobs[job].disable_interrupt)
    {
        /* Enable back interrupts because they were disabled at RUTM_ResumeMeasurement(...) */
        RTM_ENABLE_INTERRUPTS;
    }
}

/**
 * Stops the measurement and measures the runtime of the given job. \n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * For a detailed description see StartMeasurement.\n
 * \param[in] job   Index of the array entry to update.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1397}
 * \verification
 * \vsoft
 */
void RUTM_StopMeasurement(enum XRUTM_runtime_jobs_E job)
{
    u32 now = XRUTM_CaptureTimeCnt();

    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    XRUTM_ASSERT(g_internal_jobs[job].measurement_state != RUTM_MEASURE_STOPPED);

    /** it is possible to stop suspended measurement */
    if(g_internal_jobs[job].measurement_state == RUTM_MEASURE_SUSPENDED)
    {
        g_internal_jobs[job].restarttime = now;
    }

    /** After getting start and end times, another measurment of same JobID can be started; release lock */
    g_internal_jobs[job].measurement_state = RUTM_MEASURE_STOPPED;

    if(TRUE == g_internal_jobs[job].disable_interrupt)
    {
        /* Enable back interrupts because they were disabled at RUTM_StartMeasurement(...) */
        RTM_ENABLE_INTERRUPTS;
    }

    UpdateTime(job, now);
}

/**
 * Gets the job runtime saved values, in 1us resolution.
 *
 * \param[in]  job        Index of the array entry to update.
 * \param[out] p_runtime  pointer to runtime results structure.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1394}
 * \req{SwDD_SUPP, 1400}
 * \verification
 * \vsoft
 */
void RUTM_GetRuntime(struct RUTM_result_S* p_runtime, enum XRUTM_runtime_jobs_E job)
{
    XRUTM_ASSERT(p_runtime != NULL);
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    p_runtime->min = RUTM_runtime[job].runtime.min;
    p_runtime->max = RUTM_runtime[job].runtime.max;
    p_runtime->current = RUTM_runtime[job].runtime.current;
    p_runtime->ave = RUTM_runtime[job].runtime.ave;
    p_runtime->counts = RUTM_runtime[job].runtime.counts;
}

/**
 * Gets the job calltime saved values.
 *
 * \param[in]  job        Index of the array entry to update.
 * \param[out] p_calltime  pointer to calltime results structure.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1401}
 * \verification
 * \vsoft
 */
void RUTM_GetCalltime(struct RUTM_result_S* p_calltime, enum XRUTM_runtime_jobs_E job)
{
    XRUTM_ASSERT(p_calltime != NULL);
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    p_calltime->min = RUTM_runtime[job].calltime.min;
    p_calltime->max = RUTM_runtime[job].calltime.max;
    p_calltime->current = RUTM_runtime[job].calltime.current;
    p_calltime->ave = RUTM_runtime[job].calltime.ave;
    p_calltime->counts = RUTM_runtime[job].calltime.counts;
}

/**
 * Gets the state of a given runtime measurement job. \n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * \param[in] job the job id for which the current measurement state shall be returned.
 * \param[out] state the resulting state of the job as output parameter type.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1402}
 * \verification
 * \vsoft
 */
void RUTM_GetMeasurementState(enum XRUTM_runtime_jobs_E job, enum RUTM_measurement_state_E *state)
{
    XRUTM_ASSERT(state != NULL);
    XRUTM_ASSERT(job < XRUTM_RUNTIME_SIZE);

    *state = g_internal_jobs[job].measurement_state;
}

/**
 * Start a runtime period measurement.\n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * \param[in] job   Index of the array entry to update.
 * \details  The function uses a kind of stack to store the start points
 *           of a measurement.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1396}
 * \verification
 * \vsoft
 */
void RUTM_StartMeasurementPeriod(enum XRUTM_runtime_jobs_E job)
{
    g_internal_jobs_period[job].start = (u32)(XRUTM_CaptureTimeCnt() * RES_TCNT_US);
    g_internal_jobs_period[job].stop = 0;
}

/**
 * Stop a runtime period measurement \n
 * Job state is defined as \ref XRUTM_runtime_jobs_E.
 *
 * For a detailed description see StartMeasurementPeriod.\n
 * \param[in] job   Index of the array entry to update.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1397}
 * \verification
 * \vsoft
 */
void RUTM_StopMeasurementPeriod(enum XRUTM_runtime_jobs_E job)
{
    g_internal_jobs_period[job].stop = (u32)(XRUTM_CaptureTimeCnt() * RES_TCNT_US);
}

/**
 * Gets the job runtime period saved values.
 *
 * \param[in]  job           Index of the array entry to update.
 * \param[out] p_job_period  pointer to runtime_period results structure.
 * \return void
 * \requirements
 * \req{SwDD_SUPP, 1400}
 * \verification
 * \vsoft
 */
void RUTM_GetRuntimePeriod(const enum XRUTM_runtime_jobs_E job, struct RUTM_runtime_period_S *const p_job_period)
{
    *p_job_period = g_internal_jobs_period[job];
}




/**
* \}
*/
