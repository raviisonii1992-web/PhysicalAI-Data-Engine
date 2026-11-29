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
/** \file wctl_lact.h
 *
 * \brief Header file of the Work controller lact
 *
 * \addtogroup mw_wctrls
 * @{
 */


/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

#ifndef WCTL_LACT_H_ 
#define WCTL_LACT_H_ 
 
#ifdef __cplusplus
extern "C"{
#endif

#include <mw_types.h> 
#include <mwcr_ids.h> 
#include "DADI_full_cfg_S.h" 
 
#include "debb.h"
#include "evxh_cfg.h"
/******************************************************************************/ 
/*               Declaration of exported function prototypes                  */ 
/******************************************************************************/ 
/**
 * \brief Initialize the worker.
 *
 * \return        void
 */
extern void WCTL_LactInit(void); 

/**
 * \brief Run the worker.
 *
 * \param  [in]   in_execution_id   Worker execution ID
 * \return        E_OK (exit successfully) / E_NOK (exit with an error) 
 */
extern MWCR_return_type_T WCTL_LactRun(enum XEVXH_execution_id_E in_execution_id); 

/**
 * \brief Return worker information.
 *
 * \param  [out]  out_p_data    ptr to struct WCTL_Debug_Info_S struct object, to be filled with the values of start 
 *                          and end timestamps for the worker
 * \return        void 
 */
extern void WCTL_LactGetDebugInfo(struct WCTL_Lact_debug_info_S * out_p_data); 

/**
 * \brief Set worker configuration.
 *
 * \param  [in]   in_ptr_config   pointer to the worker's configuration structure
 * \return        flag representing the success of the configuration operation completion 
 */
extern bool_T WCTL_LactSetConfig(const struct LACT_cfg_S * in_ptr_config); 
 
/**
 * \brief Get worker configuration.
 *
 * \param  [in]   out_ptr_config   pointer to the worker's configuration structure
 * \return        flag representing the success of the configuration operation completion 
 */
extern bool_T WCTL_LactGetConfig(struct LACT_cfg_S * out_ptr_config); 
 
#ifdef __cplusplus
}
#endif

#endif /* WCTL_LACT_H_ */ 

/** @} */
