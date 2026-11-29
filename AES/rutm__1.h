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
 * \brief RUTM Declarations
 */

#ifndef I_RUTM_H
#define I_RUTM_H


/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup rutm
* \{
*/

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/**
 * Runtime or calltime measurement properties
 *
 * \requirements
 * \req{SwDD_SUPP, 1403}
 * \verification
 * \vsoft
 */
struct RUTM_result_S
{
    /** Runtime or calltime minimum value, in 1us resolution */
    u32 min;
    /** Runtime or calltime average value, in 1us resolution */
    u32 ave;
    /** Runtime or calltime maximum value, in 1us resolution */
    u32 max;
    /** Runtime or calltime current value, in 1us resolution */
    u32 current;
    /** Runtime or calltime counts value */
    u32 counts;
};

/**
 * Runtime structure containing runtime and calltime difference between each RUTM_StartMeasurement() call
 *
 * \requirements
 * \req{SwDD_SUPP, 1403}
 * \req{SwDD_SUPP, 1404}
 * \verification
 * \vsoft
 */
struct RUTM_runtime_S
{
    /** Runtime measurements struct */
    struct RUTM_result_S runtime;
    /** Calltime measurements struct */
    struct RUTM_result_S calltime;
};


/**
 * Runtime Period structure containing only start and end stamps
 * [artf2906266]
 *
 * \requirements
 * \req{SwDD_SUPP, 1403}
 * \req{SwDD_SUPP, 1404}
 * \verification
 * \vsoft
 */
struct RUTM_runtime_period_S
{
    u32 start;
    u32 stop;
};

/**
 * State of a measurement
 *
 * \requirements
 * \req{SwDD_SUPP, 1396}
 * \req{SwDD_SUPP, 1397}
 * \req{SwDD_SUPP, 1398}
 * \req{SwDD_SUPP, 1399}
 * \verification
 * \vsoft
 */
enum RUTM_measurement_state_E
{
    /** Measurement stopped */
    RUTM_MEASURE_STOPPED = 0,
    /** Running Measurement */
    RUTM_MEASURE_RUNNING,
    /** Measurement is in suspended state */
    RUTM_MEASURE_SUSPENDED
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/
#   ifdef  XRUTM_DOXYGEN_DOCU_GENERATION
/**
 * \def XRUTM_RUNTIME_SIZE
 * Defines the size of the measurement array. Provided by the user of RUTM module
 */
/* define only for documentation purpose! */
#       define XRUTM_RUNTIME_SIZE
#   endif

extern struct RUTM_runtime_S RUTM_runtime[XRUTM_RUNTIME_SIZE];
/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

void RUTM_Init(void);
void RUTM_InitSingle(enum XRUTM_runtime_jobs_E job);
void RUTM_SetDisableInterrupts(enum XRUTM_runtime_jobs_E job);
void RUTM_StartMeasurement(enum XRUTM_runtime_jobs_E job);
void RUTM_ResumeMeasurement(enum XRUTM_runtime_jobs_E job);
void RUTM_StopMeasurement(enum XRUTM_runtime_jobs_E job);
void RUTM_SuspendMeasurement(enum XRUTM_runtime_jobs_E job);
void RUTM_GetRuntime(struct RUTM_result_S* p_runtime, enum XRUTM_runtime_jobs_E job);
void RUTM_GetCalltime(struct RUTM_result_S* p_calltime, enum XRUTM_runtime_jobs_E job);
void RUTM_GetMeasurementState(enum XRUTM_runtime_jobs_E job, enum RUTM_measurement_state_E *state);

void RUTM_StartMeasurementPeriod(enum XRUTM_runtime_jobs_E job);
void RUTM_StopMeasurementPeriod(enum XRUTM_runtime_jobs_E job);
void RUTM_GetRuntimePeriod(const enum XRUTM_runtime_jobs_E job, struct RUTM_runtime_period_S *const p_job_period);

#ifdef XRUTM_USE_U16
XDAPM_TIME_READ_FUNC_SPECIFIER u16 XRUTM_CaptureTimeCnt(void);
#else
XDAPM_TIME_READ_FUNC_SPECIFIER u32 XRUTM_CaptureTimeCnt(void);
#endif /* XRUTM_USE_U16 */

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif  /* I_RUTM_H */

