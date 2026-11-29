/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file ADSP_mtli.c
 * \ingroup SSHU
 * \brief Simulink Shared Utilities MTLI wrapper
 *
 * Architect: Dominik Lenk
 * Owner: Robert Fiedler
 *
 */

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdbool.h"
#include "dfloat.h"

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "ADSP_mtli.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "mtlifloat.h"
#include "errt.h"

/**
 * \addtogroup SSHU
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \requirements
 *
 * \verification
 * \vreview
 */
void MTLI_ExpF32Wrap(f32 *p_result, f32 x)
{
    bool_T flag;
    flag = MTLI_ExpF32Inl(p_result, x);
    XSSHU_ERRT(flag, ERRT_ASSERT);
}

/**
 * \requirements
 *
 * \verification
 * \vreview
 */
void MTLI_FmodF32Wrap(f32 *p_result, f32 x, f32 y)
{
    bool_T flag;
    flag = MTLI_FmodF32Inl(p_result, x, y);
    XSSHU_ERRT(flag, ERRT_ASSERT);
}

/**
 * end of doxygen command ingroup
 * \}
 */
