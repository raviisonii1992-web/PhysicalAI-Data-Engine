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
 *  \file LACT_Core_data.c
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
#include "LACT_Core_private.h"

/* Invariant block signals (default storage) */
const ConstB_LACT_Core_h_T LACT_Core_ConstB =
{
    /* Start of '<S19>/rate_limiter_with_reset' */
    {
        -20000.0F,                     /* '<S28>/delta fall limit' */
        0.0F                           /* '<S28>/delta rise limit' */
    }
    /* End of '<S19>/rate_limiter_with_reset' */
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
