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
 
 
/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

#ifndef I_ADSP_DBG_SIGNALS_H
#define I_ADSP_DBG_SIGNALS_H

#ifndef APP_PLUGIN_LIB
#   ifdef APP_PLUGIN_EXPORT
#       define APP_PLUGIN_LIB __declspec(dllexport)
#   else
#       define APP_PLUGIN_LIB __declspec(dllimport)
#   endif
#endif

#include "workers_fi.h"
#include "dadi_dbg_wrkr.h"
#if (ACCF_W_ENABLE == F_DAS_ON)
#include "accf_dbg.h"
#endif
#if (ALCD_W_ENABLE == F_DAS_ON)
#include "alcd_dbg.h"
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
#include "alfu_dbg.h"
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)
#include "diva_dbg.h"
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
#include "drsm_dbg.h"
#endif
#if (EFUL_W_ENABLE == F_DAS_ON)
#include "eful_dbg.h"
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
#include "egow_dbg.h"
#endif
#if (EGPR_W_ENABLE == F_DAS_ON)
#include "egpr_dbg.h"
#endif
#if (ELCH_W_ENABLE == F_DAS_ON)
#include "elch_dbg.h"
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
#include "elmo02_dbg.h"
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)
#include "esab_dbg.h"
#endif
#if (ESPL_W_ENABLE == F_DAS_ON)
#include "espl_dbg.h"
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)
#include "fusa_dbg.h"
#endif
#if (HODL_W_ENABLE == F_DAS_ON)
#include "hodl_dbg.h"
#endif
#if (HODN_W_ENABLE == F_DAS_ON)
#include "hodn_dbg.h"
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
#include "laap_dbg.h"
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
#include "lact_dbg.h"
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
#include "loct_dbg.h"
#endif
#if (LOTQ_W_ENABLE == F_DAS_ON)
#include "lotq_dbg.h"
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
#include "lotr_dbg.h"
#endif
#if (MADE_W_ENABLE == F_DAS_ON)
#include "made_dbg.h"
#endif
#if (OBEN_W_ENABLE == F_DAS_ON)
#include "oben_dbg.h"
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)
#include "oncd_dbg.h"
#endif
#if (RLES_W_ENABLE == F_DAS_ON)
#include "rles_dbg.h"
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
#include "romo_dbg.h"
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)
#include "ropl_dbg.h"
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
#include "shil_dbg.h"
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
#include "trac_dbg.h"
#endif
#if (TRRU_W_ENABLE == F_DAS_ON)
#include "trru_dbg.h"
#endif
#if (VEFO_W_ENABLE == F_DAS_ON)
#include "vefo_dbg.h"
#endif

#ifdef __cplusplus
extern "C"{
#endif


/**
 * Routine to add worker debug data to EITP
 */
void ASIG_DBG_UpdateEitpDataC(void);

#if (ACCF_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ACCF */
extern struct ACCF_dbg_data_S getACCF_DBG_DATA();
#endif

#if (ALCD_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ALCD */
extern struct ALCD_dbg_data_S getALCD_DBG_DATA();
#endif

#if (ALFU_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ALFU */
extern struct ALFU_dbg_data_S getALFU_DBG_DATA();
#endif

#if (DIVA_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker DIVA */
extern struct DIVA_dbg_data_S getDIVA_DBG_DATA();
#endif

#if (DRSM_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker DRSM */
extern struct DRSM_dbg_data_S getDRSM_DBG_DATA();
#endif

#if (EFUL_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker EFUL */
extern struct EFUL_dbg_data_S getEFUL_DBG_DATA();
#endif

#if (EGOW_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker EGOW */
extern struct EGOW_dbg_data_S getEGOW_DBG_DATA();
#endif

#if (EGPR_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker EGPR */
extern struct EGPR_dbg_data_S getEGPR_DBG_DATA();
#endif

#if (ELCH_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ELCH */
extern struct ELCH_dbg_data_S getELCH_DBG_DATA();
#endif

#if (ELMO02_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ELMO02 */
extern struct ELMO02_dbg_data_S getELMO02_DBG_DATA();
#endif

#if (ESAB_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ESAB */
extern struct ESAB_dbg_data_S getESAB_DBG_DATA();
#endif

#if (ESPL_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ESPL */
extern struct ESPL_dbg_data_S getESPL_DBG_DATA();
#endif

#if (FUSA_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker FUSA */
extern struct FUSA_dbg_data_S getFUSA_DBG_DATA();
#endif

#if (HODL_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker HODL */
extern struct HODL_dbg_data_S getHODL_DBG_DATA();
#endif

#if (HODN_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker HODN */
extern struct HODN_dbg_data_S getHODN_DBG_DATA();
#endif

#if (LAAP_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker LAAP */
extern struct LAAP_dbg_data_S getLAAP_DBG_DATA();
#endif

#if (LACT_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker LACT */
extern struct LACT_dbg_data_S getLACT_DBG_DATA();
#endif

#if (LOCT_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker LOCT */
extern struct LOCT_dbg_data_S getLOCT_DBG_DATA();
#endif

#if (LOTQ_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker LOTQ */
extern struct LOTQ_dbg_data_S getLOTQ_DBG_DATA();
#endif

#if (LOTR_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker LOTR */
extern struct LOTR_dbg_data_S getLOTR_DBG_DATA();
#endif

#if (MADE_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker MADE */
extern struct MADE_dbg_data_S getMADE_DBG_DATA();
#endif

#if (OBEN_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker OBEN */
extern struct OBEN_dbg_data_S getOBEN_DBG_DATA();
#endif

#if (ONCD_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ONCD */
extern struct ONCD_dbg_data_S getONCD_DBG_DATA();
#endif

#if (RLES_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker RLES */
extern struct RLES_dbg_data_S getRLES_DBG_DATA();
#endif

#if (ROMO_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ROMO */
extern struct ROMO_dbg_data_S getROMO_DBG_DATA();
#endif

#if (ROPL_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker ROPL */
extern struct ROPL_dbg_data_S getROPL_DBG_DATA();
#endif

#if (SHIL_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker SHIL */
extern struct SHIL_dbg_data_S getSHIL_DBG_DATA();
#endif

#if (TRAC_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker TRAC */
extern struct TRAC_dbg_data_S getTRAC_DBG_DATA();
#endif

#if (TRRU_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker TRRU */
extern struct TRRU_dbg_data_S getTRRU_DBG_DATA();
#endif

#if (VEFO_W_ENABLE == F_DAS_ON)
/* Interface which returns debug data of the worker VEFO */
extern struct VEFO_dbg_data_S getVEFO_DBG_DATA();
#endif

#ifdef __cplusplus
}
#endif


class ASIG_DBG
{
public:
    /**
     * Interface to register EITP items
     */
    static void ASIG_DBG_RegisterEitpItems();

    /**
     * Routine to add worker debug data of event driven execution group to EITP
     */
    static void ASIG_DBG_ExecGroup40ms(const struct DADI_dbg_worker_execgroup40ms_S *p_data);

    /**
     * Routine to add worker debug data of cyclic execution group to EITP
     */
    static void ASIG_DBG_ExecGroup20ms(const struct DADI_dbg_worker_execgroup20ms_S *p_data);

private:
    ASIG_DBG() {}
};
#endif /* I_ADSP_DBG_SIGNALS_H */
