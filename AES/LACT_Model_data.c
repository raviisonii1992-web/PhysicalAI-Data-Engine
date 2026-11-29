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
 *  \file LACT_Model_data.c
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
#include "LACT_Model.h"

/* Invariant block signals (default storage) */
const ConstB_LACT_Model_T LACT_Model_ConstB =
{
    5.0F,                              /* '<S13>/Unit Conversion1' */

    /* Start of '<S6>/lateral_controller_lka' */
    {
        0.0F                           /* '<S24>/Constant4' */
    }
    ,

    /* End of '<S6>/lateral_controller_lka' */

    /* Start of '<S6>/lateral_controller_ess' */
    {
        {
            1.0F,
            1.0F
        },                             /* '<S60>/Bus Assignment' */
        0.0F,                          /* '<S22>/Constant4' */
        500.0F,                        /* '<S62>/Data Type Conversion1' */
        5.0F                           /* '<S71>/Unit Conversion1' */
    }
    /* End of '<S6>/lateral_controller_ess' */
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
