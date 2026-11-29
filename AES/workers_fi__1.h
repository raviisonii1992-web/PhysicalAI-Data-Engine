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
/** \file workers_fi.h
 *
 * \brief Header file of the workers functions identifiers.
 *
 * \addtogroup workers_fi
 * @{
 */


/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

#ifndef WORKERS_FI_H_ 
#define WORKERS_FI_H_ 
 
 
#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/ 
/*                Include common and project definition header                */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*   Definition of the workers guards according to the functions identifiers   */ 
/******************************************************************************/ 

#if (F_AD_LONG_CONTROL == F_DAS_ON)
#define ACCF_W_ENABLE (F_DAS_ON) 
#else
#define ACCF_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_INT_ALCD == F_DAS_ON)
#define ALCD_W_ENABLE (F_DAS_ON) 
#else
#define ALCD_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
#define ALFU_W_ENABLE (F_DAS_ON) 
#else
#define ALFU_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
#define DIVA_W_ENABLE (F_DAS_ON) 
#else
#define DIVA_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_DRSM_FUNCTION == F_DAS_ON)
#define DRSM_W_ENABLE (F_DAS_ON) 
#else
#define DRSM_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
#define EFUL_W_ENABLE (F_DAS_ON) 
#else
#define EFUL_W_ENABLE (F_DAS_OFF) 
#endif

#define EGOW_W_ENABLE (F_DAS_ON) 

#define EGPR_W_ENABLE (F_DAS_ON) 

#define ELCH_W_ENABLE (F_DAS_ON) 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON) || (F_AD_LATERAL_CONTROL == F_DAS_ON) || (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) || (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_SLCA_FUNCTION == F_DAS_ON)
#define ELMO02_W_ENABLE (F_DAS_ON) 
#else
#define ELMO02_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
#define ESAB_W_ENABLE (F_DAS_ON) 
#else
#define ESAB_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
#define ESPL_W_ENABLE (F_DAS_ON) 
#else
#define ESPL_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON) || (F_AD_FUSA_LONG == F_DAS_ON)
#define FUSA_W_ENABLE (F_DAS_ON) 
#else
#define FUSA_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_HOD_FUNCTION == F_DAS_ON)
#define HODL_W_ENABLE (F_DAS_ON) 
#else
#define HODL_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_HOD_NN_ALGO == F_DAS_ON)
#define HODN_W_ENABLE (F_DAS_ON) 
#else
#define HODN_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) || (F_AD_SLCA_FUNCTION == F_DAS_ON)
#define LAAP_W_ENABLE (F_DAS_ON) 
#else
#define LAAP_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
#define LACT_W_ENABLE (F_DAS_ON) 
#else
#define LACT_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
#define LOCT_W_ENABLE (F_DAS_ON) 
#else
#define LOCT_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
#define LOTQ_W_ENABLE (F_DAS_ON) 
#else
#define LOTQ_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_CROSSING_TARGETS == F_DAS_ON) || (F_AD_LONG_TARGETS == F_DAS_ON)
#define LOTR_W_ENABLE (F_DAS_ON) 
#else
#define LOTR_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_MAP_FUSION == F_DAS_ON)
#define MADE_W_ENABLE (F_DAS_ON) 
#else
#define MADE_W_ENABLE (F_DAS_OFF) 
#endif

#define OBEN_W_ENABLE (F_DAS_ON) 

#if (F_AD_ONCD_INFO == F_DAS_ON)
#define ONCD_W_ENABLE (F_DAS_ON) 
#else
#define ONCD_W_ENABLE (F_DAS_OFF) 
#endif

#define RLES_W_ENABLE (F_DAS_ON) 

#define ROMO_W_ENABLE (F_DAS_ON) 

#if (F_AD_ROUTE_PLANNING == F_DAS_ON)
#define ROPL_W_ENABLE (F_DAS_ON) 
#else
#define ROPL_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_SHIFT_IN_LANE == F_DAS_ON)
#define SHIL_W_ENABLE (F_DAS_ON) 
#else
#define SHIL_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_ROUTE_PLANNING == F_DAS_ON)
#define TRAC_W_ENABLE (F_DAS_ON) 
#else
#define TRAC_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
#define TRRU_W_ENABLE (F_DAS_ON) 
#else
#define TRRU_W_ENABLE (F_DAS_OFF) 
#endif

#if (F_AD_VEH_FOLLOW == F_DAS_ON)
#define VEFO_W_ENABLE (F_DAS_ON) 
#else
#define VEFO_W_ENABLE (F_DAS_OFF) 
#endif

#ifdef __cplusplus
}
#endif
#endif  /* WORKERS_FI_H_ */ 

/** @} */

