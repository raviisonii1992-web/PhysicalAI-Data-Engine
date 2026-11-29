/******************************************************************************/
/*                                                                            */
/*   VALEO VIAS Egypt                                                         */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file ebpl_dbg.c
 * \ingroup ebpl
 * \brief Edebug interface for ebpl
 *
 * Function logic for autonomous emergency breaking master module.
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM:%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR:%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS:%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Frantisek Laluha, SF   </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT:%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> EBPL </td></tr>
 * <tr> <td> TARGET:    </td> <td> All  </td></tr>
 * </table>
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#ifdef XEBPL_DBG_ENABLE
#include "ebpl_dbg.h"

/**
 * \addtogroup ebpl
 * \{
 */
/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
static struct  EBPL_dbg_data_S ebpl_dbg;
static enum CAFC_fcw_sensitivity_E g_fcw_sensitivity;

/******************************************************************************/
/*                     Definition of interface functions                      */
/******************************************************************************/

void EBPL_GetDebugData(struct EBPL_dbg_data_S* p_dbg_data)
{
    *p_dbg_data = ebpl_dbg;
}

void EBPL_DbgSetPrimaryTarget(struct EBPL_target_S* p_primary_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                              , bool_T external_tracker_mode
#endif
                              )
{
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if (TRUE == external_tracker_mode)
    {
        ebpl_dbg.primary_target_cv = *p_primary_target;
    }
    else
#endif
    {
        ebpl_dbg.primary_target = *p_primary_target;
    }
}

void EBPL_DbgSetCollisionTargetType(const enum CAFC_collision_target_type_E collision_target_type
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                    , bool_T external_tracker_mode
#endif
                                    )
{
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if (TRUE == external_tracker_mode)
    {
        ebpl_dbg.collision_target_type_cv = collision_target_type;
    }
    else
#endif
    {
        ebpl_dbg.collision_target_type = collision_target_type;
    }
}

void EBPL_DbgSetCommand(struct EBPL_command_daste_S *p_daste_command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                        , bool_T external_tracker_mode
#endif
                       )
{
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if (TRUE == external_tracker_mode)
    {
        ebpl_dbg.command_cv = *p_daste_command;
    }
    else
#endif
    {
        ebpl_dbg.command = *p_daste_command;
    }
}

void EBPL_DbgSetHostAcceleration(si16 long_acc_mm_per_s2)
{
    ebpl_dbg.host_long_acc_mm_per_s2 = long_acc_mm_per_s2;
}

/**
 * Set the forward collision sensitivity.
 * \param[in] The sensitivity level.
 */
void EBPL_DbgSetFcwSensitivity(const enum CAFC_fcw_sensitivity_E fcw_sensitivity)
{
    g_fcw_sensitivity = fcw_sensitivity;

}

/**
 * Get the forward collision sensitivity.
 * \return The sensitivity level.
 */
enum CAFC_fcw_sensitivity_E EBPL_DbgGetFcwSensitivity(void)
{
    return g_fcw_sensitivity;
}

enum CAFC_collision_target_type_E EBPL_DbgGetCollisionTargetType(void)
{
    return ebpl_dbg.collision_target_type;
}

void EBPL_GetCollisionTarget(struct EBPL_target_S* const p_collision_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                              , bool_T external_tracker_mode
#endif
                              )
{
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if (TRUE == external_tracker_mode)
    {
        *p_collision_target = ebpl_dbg.primary_target_cv;
    }
    else
#endif
    {
        *p_collision_target = ebpl_dbg.primary_target;
    }
}

#endif /* XEBPL_DBG_ENABLE */
/**
 * \}
 */
