/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Smart Village Alexandria Desert Rd                                       */
/*   Cairo                                                                     */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file dapm_fun_cfg.h
 * \ingroup fun
 * \brief Configuraiton for all dapm_fun subsystems.
 */
#ifndef DAPM_FUN_CFG_H_
#define DAPM_FUN_CFG_H_

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "dassert.h"
#include "tmp_pdf.h"
#include "dapm_cfg.h"
#include "dapm_svc.h"

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#include "mopm_cfg.h"
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
#include "colm_cfg.h"
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#include "pflm.h"
#endif

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_MANAGER_2 == F_DAS_ON))
#include "film_cfg.h"
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
#include "vdim_cfg.h"
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
#include "tanm.h"
#endif

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
#include "gmpm_cfg.h"
#endif

#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
#include "vtrm.h"
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#include "hmim_cfg.h"
#endif


#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_MANAGER_2 == F_DAS_ON))
/**
 * \param[in] p_film_cfg, p_dapm_cfg inputs 
 * \param[out] p_fila_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetFilaCfg
 * get fila Paramters 
 */
void DAPM_CfgGetFilaCfg(const struct DAPM_film_cfg_S *p_film_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct FILM_cfg_S *p_fila_subsystem_cfg);
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * \param[in] p_mopm_cfg, p_dapm_cfg inputs  
 * \param[out] p_mopl_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetMoplCfg
 * get mopl Paramters 
 */
void DAPM_CfgGetMoplCfg(const struct DAPM_mopm_cfg_S *p_mopm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct MOPL_cfg_S * p_mopl_subsystem_cfg);
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
/**
 * \param[in] p_cola_cfg, p_dapm_cfg inputs 
 * \param[out] p_cola_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetColaCfg
 * get cola Paramters 
 */
void DAPM_CfgGetColaCfg(const struct DAPM_colm_cfg_S *p_colm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct COLM_cfg_S *p_cola_subsystem_cfg);
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * \param[in]   p_pflw_cfg_in   System PFLW configuration.
 * \param[in]   p_dapm_cfg      System DAPM configuraiton.
 * \param[in]   p_cola_cfg      System COLM configuraiton.
 * \param[out]  p_pflm_cfg_out  Subsystem tailored configuration.
 * @brief Gather PFLW configuration parameters.
 */
void DAPM_CfgGetPflwCfg(const struct DAPM_pflw_cfg_S *const p_pflw_cfg_in,
                        const struct DAPM_dapm_cfg_S *const p_dapm_cfg,
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                        const struct DAPM_colm_cfg_S *p_cola_cfg,
#endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */
                        struct PFLM_config_S *const p_pflm_cfg_out);
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * \param[in] p_vdim_cfg, p_dapm_cfg, p_colm_cfg inputs 
 * \param[out] p_vdil_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetVdilCfg
 * get vdil Paramters 
 */
void DAPM_CfgGetVdilCfg(const struct DAPM_vdim_cfg_S *p_vdim_cfg,
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct VDIM_cfg_S *p_vdil_subsystem_cfg
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                       ,const struct DAPM_colm_cfg_S *p_colm_cfg
#endif
                        );
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
/**
 * \param[in] p_tanm_cfg, p_dapm_cfg inputs 
 * \param[out] p_tang_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetTangCfg
 * get Tang Paramters 
 */
void DAPM_CfgGetTangCfg(const struct DAPM_TANM_cfg_S *p_tanm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct TANM_cfg_S *p_tang_subsystem_cfg);
#endif


#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
/**
 * \param[in] p_gmpm_cfg, p_dapm_cfg inputs 
 * \param[out] p_gmps_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetGmpsCfg
 * get gmps Paramters 
 */
void DAPM_CfgGetGmpsCfg(const struct DAPM_gmpm_cfg_S *p_gmpm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct GMPM_cfg_S *p_gmps_subsystem_cfg);
#endif

#if ((F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON) )
/**
 * \param[in] p_gmpm_cfg, p_dapm_cfg inputs 
 * \param[out] p_vtrm_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetVtrmCfg
 * get vtrm Paramters 
 */
void DAPM_CfgGetVtrmCfg(
# if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    const struct DAPM_gmpm_cfg_S *p_gmpm_cfg, 
# endif /*(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct VTRM_cfg_S *p_vtrm_subsystem_cfg);
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
/**
 * \param[in] p_film_cfg, p_dapm_cfg inputs 
 * \param[out] p_hmih_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetHmihCfg
 * get hmih Paramters 
 */
void DAPM_CfgGetHmihCfg(const struct DAPM_film_cfg_S *p_film_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        struct HMIM_cfg_S *p_hmih_subsystem_cfg);
#endif

#endif /* DAPM_FUN_CFG_H_ */
