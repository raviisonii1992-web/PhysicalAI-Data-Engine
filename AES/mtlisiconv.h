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

/** \file mtlisiconv.h
 * \ingroup mtli
 * \brief MTLI Declarations
 */

#ifndef I_MTLISICONV_H
#define I_MTLISICONV_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup mtli
* \{
*/

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/* Centimeters to meters */
#define MTLI_CM_TO_M_F32 0.01F
/* Centimeters to millimeters */
#define MTLI_CM_TO_MM_F32 10.0F
/* Meters to centimeters */
#define MTLI_M_TO_CM_F32 100.0F
/* Meters to millimeters */
#define MTLI_M_TO_MM_F32 1000.0F
/* Millimeters to meters */
#define MTLI_MM_TO_M_F32 0.001F
/* Millimeters to centimeters */
#define MTLI_MM_TO_CM_F32 0.1F
/* Miles to kilometers */
#define MTLI_MILES_TO_KM_F32 1.60934F
/* Kilometers to miles */
#define MTLI_KM_TO_MILES_F32 0.62137F
/* Kilometers per hour to meters per second */
#define MTLI_KPH_TO_MPS_F32 0.27777777F
/* Meters per second to kilometers per hour */
#define MTLI_MPS_TO_KPH_F32 3.6F
/* Kilometers per hour to centimeters per second */
#define MTLI_KPH_TO_CMPS_F32 27.777777F
/* Centimeters per second to kilometers per hour */
#define MTLI_CMPS_TO_KPH_F32 0.036F
/* Deci-degrees to degree */
#define MTLI_DDEG_TO_DEG_F32 0.1F
/* Degrees to Deci-degrees */
#define MTLI_DEG_TO_DDEG_F32 10.0F
/* Milliradians to radians */
#define MTLI_MRAD_TO_RAD_F32 0.001F
/* Radians to milliradians */
#define MTLI_RAD_TO_MRAD_F32 1000.0F
/* Milliseconds to seconds */
#define MTLI_MSEC_TO_SEC_F32 0.001F
/* Milliseconds to microseconds */
#define MTLI_MSEC_TO_USEC_F32 1000.0F
/* Microseconds to milliseconds */
#define MTLI_USEC_TO_MSEC_F32 0.001F
/* Microseconds to seconds */
#define MTLI_USEC_TO_SEC_F32 0.000001F
/* Seconds to milliseconds */
#define MTLI_SEC_TO_MSEC_F32 1000.0F
/* Seconds to microseconds */
#define MTLI_SEC_TO_USEC_F32 1000000.0F

/******************************************************************************/
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/


/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/** \cond XMTLI_SECTION */

/**
 * Converts centimeters per second to kilometers per hour.
 * Saturates if the result cannot be expressed in si16.
 */
si16 MTLI_ConvCmpsToKphSi16(const si16 input_cmps);

/**
 * Converts centimeters per second to kilometers per hour.
 * Saturates if the result cannot be expressed in si32.
 */
si32 MTLI_ConvCmpsToKphSi32(const si32 input_cmps);

/**
 * Converts kilometers per hour to centimeters per second.
 * Saturates if the result cannot be expressed in si16.
 */
si16 MTLI_ConvKphToCmpsSi16(const si16 input_kmph);

/**
 * Converts kilometers per hour to centimeters per second.
 * Saturates if the result cannot be expressed in si32.
 */
si32 MTLI_ConvKphToCmpsSi32(const si32 input_kmph);

/** \endcond */

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLISICONV_H */
