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
/** \file workers_config.h
 *
 * \brief Header file of the Work controller configuration.
 *
 * \addtogroup mw_wctrls_config
 * @{
 */


/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

#ifndef WORKERS_CONFIG_H_ 
#define WORKERS_CONFIG_H_ 
 
#include <mw_types.h> 
 
#include "evxh_cfg.h"
/******************************************************************************/ 
/*               Declaration of exported function prototypes                  */ 
/******************************************************************************/ 
/**
 * \brief Initialize the worker.
 *
 * \param  [in]   in_worker_id    one of the worker's IDs defined in mwcr_ids.h
 * \return        void
 */
extern void WCTL_InitWorkers(void); 

/**
 * \brief Set worker configuration.
 *
 * \param  [in]   in_worker_id    one of the worker's IDs defined in mwcr_ids.h
 * \param  [in]   in_ptr_config   void pointer to configuration structure
 * \return        bool_T flag representing the success of the configuration operation completion
 */
extern bool_T WCTL_SetWorkerConfig(enum MWCR_workers_ids_E in_worker_id,const void * in_ptr_config); 

/**
 * \brief Get worker configuration.
 *
 * \param  [in]   in_worker_id    one of the worker's IDs defined in mwcr_ids.h
 * \param  [in]   out_ptr_config   void pointer to configuration structure
 * \return        bool_T flag representing the success of the configuration operation completion
 */
extern bool_T WCTL_GetWorkerConfig(enum MWCR_workers_ids_E in_worker_id, void * out_ptr_config); 

/**
 * \brief Run worker.
 *
 * \param  [in]   in_worker_id    one of the worker's IDs defined in mwcr_ids.h
 * \param  [in]   in_execution_id Worker execution ID
 * \return        E_OK (exit successfully) / E_NOK (exit with an error) 
 */
extern MWCR_return_type_T WCTL_RunList(enum MWCR_workers_ids_E in_worker_id, enum XEVXH_execution_id_E in_execution_id); 

#endif /* WORKERS_CONFIG_H_ */ 
/** @} */
