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
 *  \file LACT_common.h
 *
 *   Owner:                  see wrapper file
 *   TARGET:                 Platform
 *   Simulink Coder version: 24.2 (R2024b) 21-Jun-2024
 */

#ifndef LACT_common_h_
#define LACT_common_h_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"

/* Exported data declaration */
/* Declaration for custom storage class: ExportToFile */
extern f32 LACT_GRAV_ACC_MPS2;

/* gravitational constant */
extern f32 LACT_MRAD10TH2RAD;

/* scaling from percent */
extern u8 LACT_NV_WRITE_TIME_S;

/* Minimum interval between nvm write calls */
extern f32 LACT_PERC2FAC;

/* scaling from percent */
extern u8 LACT_SAMPLING_FREQ_HZ;

/* Sampling frequency */
#endif                                 /* LACT_common_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
