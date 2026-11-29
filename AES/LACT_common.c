/*
 *  ============================================================================
 *
 *     Valeo Schalter und Sensoren GmbH
 *     Laiernstrasse 12
 *     74321 Bietigheim-Bissingen
 *
 *     All rights reserved. Distribution or duplication without previous
 *     written agreement of the owner prohibited.
 *
 *  ============================================================================
 *
 *
 *  \file LACT_common.c
 *
 *   Owner:                  see wrapper file
 *   TARGET:                 Platform
 *   Simulink Coder version: 24.2 (R2024b) 21-Jun-2024
 *
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Custom Processor->Custom
 * Code generation objectives:
 *    1. Safety precaution
 *    2. Traceability
 *    3. Execution efficiency
 *    4. ROM efficiency
 *    5. RAM efficiency
 *    6. MISRA C:2012 guidelines
 * Validation result: Not run
 */

#include "tmp_pdf.h"
#include "LACT_common.h"
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#include "zero_crossing_types.h"
#include "LACT_Model_types.h"

/* Exported data definition */

/* Definition for custom storage class: ExportToFile */
f32 LACT_GRAV_ACC_MPS2 = 9.81F;        /* gravitational constant */
f32 LACT_MRAD10TH2RAD = 0.0001F;       /* scaling from percent */
u8 LACT_NV_WRITE_TIME_S = 90U;         /* Minimum interval between nvm write calls */
f32 LACT_PERC2FAC = 0.01F;             /* scaling from percent */
u8 LACT_SAMPLING_FREQ_HZ = 50U;        /* Sampling frequency */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
