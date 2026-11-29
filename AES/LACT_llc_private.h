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
 *  \file LACT_llc_private.h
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

#ifndef LACT_llc_private_h_
#define LACT_llc_private_h_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#include "LACT_llc_types.h"
#include "sim_lact_cfg.h"

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: ExternConstPtr */
extern const LACT_cfg_T *gp_lact_cfg;  /* Referenced by:
                                        * '<S1>/klc_integration_switch_off_speed'
                                        * '<S1>/klc_integration_switch_on_speed'
                                        * '<S5>/Constant'
                                        * '<S6>/Constant'
                                        * '<S12>/llc_inst_value_d_gain_filter'
                                        * '<S13>/llc_inst_value_ff_derivative_fil'
                                        * '<S17>/core_params2'
                                        */

/* Module configuration */
#endif                                 /* LACT_llc_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
