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

/** \file cafm_input_callbacks.h
 *
 * \ingroup cafm
 * \brief   CAFM configurations.
 *
 */
 
#ifndef I_CAFM_INPUT_CALLBACKS_H
#define I_CAFM_INPUT_CALLBACKS_H

#include "capp.h"

#include "cafc.h"

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                       Static module configuration                          */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
struct CAFM_driver_hmi_input_S
{
    /**
     * Sensitivity level of forward collision warning
     */
    enum CAFC_fcw_sensitivity_E fcw_sensitivity;

    /*
     * Driving side of the current country (left hand driving, right hand driving, unknown).
     * Should be dynamically determined via current position.
     * Set to UNKNOWN in case such information is not available.
     * Required for BSIS ( \b F_DAS_CAFS_BSIS_MOIS_1 )
     */
    enum CAPP_side_E driving_side;

};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/*
 ** Name      : XCAFM_Get_DriverHmiInput
 * Description: used to get CAFM_driver_hmi_input_S
 * Notes      : None
 * Trigger    : Called By CAFM and implemented by P1 Wrapper
 * Arguments  : param[in] pointer to CAFM_driver_hmi_input_S
 * Return     : void
*/
extern void XCAFM_Get_DriverHmiInput(struct CAFM_driver_hmi_input_S  *out_p_driver_hmi_input_cafm);

#ifdef __cplusplus
}
#endif

#endif  /* I_CAFM_INPUT_CALLBACKS_H */
