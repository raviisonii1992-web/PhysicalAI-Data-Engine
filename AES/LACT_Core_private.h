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
 *  \file LACT_Core_private.h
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

#ifndef LACT_Core_private_h_
#define LACT_Core_private_h_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#include "LACT_Core_types.h"
#include "LACT_Core.h"
#include "sim_lact_cfg.h"
#include "sim_DADI_full_cfg_S.h"

/* Invariant block signals (default storage) */
extern const ConstB_LACT_Core_h_T LACT_Core_ConstB;

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: ExternConstPtr */
extern const LACT_cfg_T *gp_lact_cfg;  /* Referenced by:
                                        * '<S31>/Constant'
                                        * '<S32>/Constant'
                                        * '<S33>/Constant'
                                        * '<S34>/Constant'
                                        * '<S14>/ke_ssg'
                                        * '<S37>/ke_ssg'
                                        */

/* Module configuration */
extern const CASP_variant_cfg_T *gp_lact_var_config;/* Referenced by:
                                                     * '<S41>/ke_wheelbase'
                                                     * '<S14>/ke_wheelbase'
                                                     * '<S37>/ke_wheelbase'
                                                     */

/* Variant configuration */
#endif                                 /* LACT_Core_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
