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

/** \file dapm_diag.h
 * \brief This file defines the interfaces for the UPSM USV diagnostic.
 *
 */

#ifndef I_DAPM_DIAG_H
#define I_DAPM_DIAG_H


#ifdef __cplusplus
extern "C"
{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
#define DAPM_IFD_SET_TESTED_ERR_MASK         0x01u /*bit0*/
#define DAPM_IFD_SET_PRESENT_ERR_MASK        0x02u /*bit1*/
#define DAPM_IFD_PRES_AND_TEST_MASK          (u8)(DAPM_IFD_SET_TESTED_ERR_MASK | DAPM_IFD_SET_PRESENT_ERR_MASK)
#define DAPM_IFD_SET_DEBOUNCED_ERR_MASK      0x04u /*bit2*/
#define DAPM_IFD_SET_TEST_DEBOUNCED_ERR_MASK (u8)(DAPM_IFD_SET_TESTED_ERR_MASK | DAPM_IFD_SET_DEBOUNCED_ERR_MASK)
#define DAPM_IFD_TEST_PRES_DEBOUNCE_ERR_MASK (u8)(DAPM_IFD_SET_DEBOUNCED_ERR_MASK | DAPM_IFD_PRES_AND_TEST_MASK)

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
/**
 * Sensor diagnosis error IDs reported to P1.
 */
enum DAPM_diag_sens_err_E
{
    DAPM_SENS_ERR_ID_SENS_DISC     = 0,    /**< Sensor disconnected, FRAME_TO err id */
    DAPM_SENS_ERR_ID_INTERNAL      = 1,    /**< Sensor internal error:
                                              The CRM/PDCM response is received but the PDCM/CRM
                                              response is missing (E07b electrical pulse)*/
    DAPM_SENS_ERR_ID_MEMBRANE      = 2,    /**< Sensor membrane err id */
    DAPM_SENS_ERR_ID_CFG           = 3,    /**< Sensor cfg error id: DSI3 config CRC error, Diag Mode CRC err*/
    DAPM_SENS_ERR_ID_DSI3          = 4,    /**< Sensor DSI-3 error: DSI3 communication CRC err, PDCM/CRM CRC err,
                                                                    Invalid command or slave address err, symbol err,
                                                                    RX_TO err, DSI3 CRC err and invalid data (set access pointer and read sens id) */
    DAPM_SENS_ERR_ID_DSI3_DATA     = 5,    /**< Sensor DSI-3 data error: Early or Late Read err, PDCM_KAC err*/
    DAPM_SENS_ERR_ID_TSD           = 6,    /**< Sensor Diag. thermal shutdown error id */
    DAPM_SENS_ERR_ID_TW            = 7,    /**< Sensor Diag. thermal warning error id */

    DAPM_SENS_ERR_ID_RESERVED      = 8,    /**< RESERVED sensor error id*/
    DAPM_SENS_ERR_ID_TX_CUR_DECRE  = 9,    /**< Sensor tx current decreased:
                                                Sensor Diag. under-voltage or over-voltage (DIAG_UV_OV)
                                               (VSUP_OV and VSUP_TX_LOW) FOV decreased*/
    DAPM_SENS_ERR_ID_ASIC_HW       = 10,   /**< Sensor ASIC HW error: 3v3_sup_ov, 1v8_sup_ov, DIG_RESET, DRVC_FAILDET,
                                                TX_NDMOS_FAILDET, TX_CURR_FAILDET, TX_NO_CURR_FAILDET, RXN_INP_FAILDET,
                                                RX_INP_FAILDET, RX_COMMO_FAILDET, DSP_LBIST_FAILDET*/
    DAPM_SENS_ERR_ID_EEPROM        = 11,   /**< Sensor EEPROM err: VALEO_EEPROM CRC Error (EEPROM_CRC), CS_OUT_OF_RANGE,
                                               LS_OUT_OF_RANGE, RS_OUT_OF_RANGE, C0_OUT_OF_RANGE, LP_OUT_OF_RANGE,
                                               EEPROM_PROG_FAIL, ONSEMI_EEPROM_CRC*/
    DAPM_SENS_ERR_ID_SHORT_GND     = 12,   /**< Sensor short to ground err: Over current bottom detected by receiver
                                                OVCR1B , OVCR2B*/
    DAPM_SENS_ERR_ID_SHORT_TO_BAT  = 13,     /**< Sensor short to battery err: Over current top detected by receiver
                                                OVCR1T , OVCR2T */
    DAPM_SENS_ERR_ID_COMM_SAFETY    = 14,    /**< Sensor Communication Safety error due to general safety flag
                                                       without detailed safety flag error*/
    DAPM_SENS_ERR_ID_MAX           = 15   /**< Usv maximum sensor error Id. */
};

/**
 * This is Sensor reason ID for each of the sensor errors reported to P1 for 10.2 sensors
 */

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) || (F_DAS_ULSD_USV_3 == F_DAS_ON))
/* enum holding the reason of reported DISC Error for USV10.2 & USV10.3 */
enum DAPM_diag_disc_sens_err_reason_E
{
        DAPM_SENS_DISC_ERR_REASON_0_DGC_DISC                      = 0,
        DAPM_SENS_DISC_ERR_REASON_1_DGC_FRAME_TIMEOUT             = 1,
        DAPM_SENS_DISC_ERR_REASON_MAX                             = 2
};

/* enum holding the reason of reported Internal Error for USV10.2 & USV10.3 */
enum DAPM_diag_internal_sens_err_reason_E
{
        DAPM_SENS_INTERNAL_ERR_REASON_0_DGC_INTERNAL              = 0,
        DAPM_SENS_INTERNAL_ERR_REASON_MAX                         = 1
};

/* enum holding the reason of reported Membrane Error for USV10.2 & USV10.3 */
enum DAPM_diag_membrane_sens_err_reason_E
{
        DAPM_SENS_MEMBRANE_ERR_REASON_0_USFC_BLOCK_BROKEN         = 0,
        DAPM_SENS_MEMBRANE_ERR_REASON_MAX                         = 1
};

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) && (F_DAS_ULSD_USV_3 == F_DAS_ON))
/* enum holding the reason of reported CFG Error for USV10.2 */
enum DAPM_diag_cfg_sens_err_reason_E
{
        DAPM_SENS_CFG_ERR_REASON_0_DGC_DSI3_CFG_CRC               = 0,
        DAPM_SENS_CFG_ERR_REASON_1_USFC_DSI3_CFG_CRC              = 1,
        DAPM_SENS_CFG_ERR_REASON_2_DGC_CRC_MODE_0                 = 2,
        DAPM_SENS_CFG_ERR_REASON_3_DGC_CRC_MODE_1                 = 3,
        DAPM_SENS_CFG_ERR_REASON_4_DGC_CRC_MODE_2                 = 4,
        DAPM_SENS_CFG_ERR_REASON_5_DGC_CRC_MODE_3                 = 5,
        DAPM_SENS_CFG_ERR_REASON_6_DGC_CRC_MODE_4                 = 6,
        DAPM_SENS_CFG_ERR_REASON_7_DGC_CRC_MODE_5                 = 7,
        DAPM_SENS_CFG_ERR_REASON_8_DGC_CRC_MODE_6                 = 8,
        DAPM_SENS_CFG_ERR_REASON_9_DGC_CRC_MODE_7                 = 9,
        DAPM_SENS_CFG_ERR_REASON_10_OTC_EXTRACT_ERR               = 10,
        DAPM_SENS_CFG_ERR_REASON_11_COAD_EXTRACT_ERR              = 11,
        DAPM_SENS_CFG_ERR_REASON_12_DGC_INVALID_DSI3_CH           = 12,
        DAPM_SENS_CFG_ERR_REASON_13_OTC_CORRUPTION                = 13,
        
        DAPM_SENS_CFG_ERR_REASON_0_DGC_SM_DSI3_CFG_CRC            = 0,
        DAPM_SENS_CFG_ERR_REASON_1_DGC_COMPR_MODE_UNKNOWN         = 1,
        DAPM_SENS_CFG_ERR_REASON_MAX                              = 14
};

#elif (F_DAS_ULSD_USV_2 == F_DAS_ON)
/* enum holding the reason of reported CFG Error for USV10.2 */
enum DAPM_diag_cfg_sens_err_reason_E
{
        DAPM_SENS_CFG_ERR_REASON_0_DGC_DSI3_CFG_CRC               = 0,
        DAPM_SENS_CFG_ERR_REASON_1_USFC_DSI3_CFG_CRC              = 1,
        DAPM_SENS_CFG_ERR_REASON_2_DGC_CRC_MODE_0                 = 2,
        DAPM_SENS_CFG_ERR_REASON_3_DGC_CRC_MODE_1                 = 3,
        DAPM_SENS_CFG_ERR_REASON_4_DGC_CRC_MODE_2                 = 4,
        DAPM_SENS_CFG_ERR_REASON_5_DGC_CRC_MODE_3                 = 5,
        DAPM_SENS_CFG_ERR_REASON_6_DGC_CRC_MODE_4                 = 6,
        DAPM_SENS_CFG_ERR_REASON_7_DGC_CRC_MODE_5                 = 7,
        DAPM_SENS_CFG_ERR_REASON_8_DGC_CRC_MODE_6                 = 8,
        DAPM_SENS_CFG_ERR_REASON_9_DGC_CRC_MODE_7                 = 9,
        DAPM_SENS_CFG_ERR_REASON_10_OTC_EXTRACT_ERR               = 10,
        DAPM_SENS_CFG_ERR_REASON_11_COAD_EXTRACT_ERR              = 11,
        DAPM_SENS_CFG_ERR_REASON_12_DGC_INVALID_DSI3_CH           = 12,
        DAPM_SENS_CFG_ERR_REASON_13_OTC_CORRUPTION                = 13,
        DAPM_SENS_CFG_ERR_REASON_MAX                              = 14
};

#elif (F_DAS_ULSD_USV_3 == F_DAS_ON)

/* enum holding the reason of reported CFG Error for USV10.3 */
enum DAPM_diag_cfg_sens_err_reason_E
{
        DAPM_SENS_CFG_ERR_REASON_0_DGC_SM_DSI3_CFG_CRC            = 0,
        DAPM_SENS_CFG_ERR_REASON_1_DGC_COMPR_MODE_UNKNOWN         = 1,
        DAPM_SENS_CFG_ERR_REASON_2_DGC_CRC_MODE_0                 = 2,
        DAPM_SENS_CFG_ERR_REASON_3_DGC_CRC_MODE_1                 = 3,
        DAPM_SENS_CFG_ERR_REASON_4_DGC_CRC_MODE_2                 = 4,
        DAPM_SENS_CFG_ERR_REASON_5_DGC_CRC_MODE_3                 = 5,
        DAPM_SENS_CFG_ERR_REASON_6_DGC_CRC_MODE_4                 = 6,
        DAPM_SENS_CFG_ERR_REASON_7_DGC_CRC_MODE_5                 = 7,
        DAPM_SENS_CFG_ERR_REASON_8_DGC_CRC_MODE_6                 = 8,
        DAPM_SENS_CFG_ERR_REASON_9_DGC_CRC_MODE_7                 = 9,
        DAPM_SENS_CFG_ERR_REASON_10_OTC_EXTRACT_ERR               = 10,
        DAPM_SENS_CFG_ERR_REASON_11_COAD_EXTRACT_ERR              = 11,
        DAPM_SENS_CFG_ERR_REASON_12_DGC_INVALID_DSI3_CH           = 12,
        DAPM_SENS_CFG_ERR_REASON_13_OTC_CORRUPTION                = 13,
        DAPM_SENS_CFG_ERR_REASON_MAX                              = 14
};
#endif /* #if (F_DAS_ULSD_USV_2 == F_DAS_ON) - #elif (F_DAS_ULSD_USV_3 == F_DAS_ON) */

/* enum holding the reason of reported DSI3 Error for USV10.2 & USV10.3 */
enum DAPM_diag_dsi3_sens_err_reason_E
{
        DAPM_SENS_DSI3_ERR_REASON_0_DGC_DSI3_COMM_CRC             = 0,
        DAPM_SENS_DSI3_ERR_REASON_1_USFC_DSI3_COMM_CRC            = 1,
        DAPM_SENS_DSI3_ERR_REASON_2_DGC_SYMBOL_ERR                = 2,
        DAPM_SENS_DSI3_ERR_REASON_3_DGC_RX_TIMEOUT                = 3,
        DAPM_SENS_DSI3_ERR_REASON_4_DGC_DSI3_CRC                  = 4,
        DAPM_SENS_DSI3_ERR_REASON_5_USFC_PDCM_CRC                 = 5,
        DAPM_SENS_DSI3_ERR_REASON_6_DGC_INVALID_DATA              = 6,
        DAPM_SENS_DSI3_ERR_REASON_MAX                             = 7
};

/* enum holding the reason of reported DSI3 Data Error for USV10.2 & USV10.3 */
enum DAPM_diag_dsi3_data_sens_err_reason_E
{
        DAPM_SENS_DSI3_DATA_ERR_REASON_0_USFC_DSI3_ELR            = 0,
        DAPM_SENS_DSI3_DATA_ERR_REASON_1_DGC_PDCM_KAC             = 1,
        DAPM_SENS_DSI3_DATA_ERR_REASON_2_USFC_DSI3_KAC            = 2,
        DAPM_SENS_DSI3_DATA_ERR_REASON_MAX                        = 3
};

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) && (F_DAS_ULSD_USV_3 == F_DAS_ON))
enum DAPM_diag_tsd_sens_err_reason_E
{
        DAPM_SENS_THERMAL_SD_ERR_REASON_0_DGC_TSD                 = 0,
        DAPM_SENS_THERMAL_SD_ERR_REASON_0_DGC_SHUTDOWN_TX         = 1,
        DAPM_SENS_THERMAL_SD_ERR_REASON_MAX                       = 2
};

#elif (F_DAS_ULSD_USV_2 == F_DAS_ON)
/* enum holding the reason of reported Thermal Shutdown Error for USV10.2 */
enum DAPM_diag_tsd_sens_err_reason_E
{
        DAPM_SENS_THERMAL_SD_ERR_REASON_0_DGC_TSD                 = 0,
        DAPM_SENS_THERMAL_SD_ERR_REASON_MAX                       = 1
};

#elif (F_DAS_ULSD_USV_3 == F_DAS_ON)

/* enum holding the reason of reported Thermal Shutdown Error for USV10.3 */
enum DAPM_diag_tsd_sens_err_reason_E
{
        DAPM_SENS_THERMAL_SD_ERR_REASON_0_DGC_SHUTDOWN_TX         = 0,
        DAPM_SENS_THERMAL_SD_ERR_REASON_MAX                       = 1
};
#endif /* #if (F_DAS_ULSD_USV_2 == F_DAS_ON) - #elif (F_DAS_ULSD_USV_3 == F_DAS_ON) */

/* enum holding the reason of reported Thermal Warning Error for USV10.2 & USV10.3 */
enum DAPM_diag_tw_sens_err_reason_E
{
        DAPM_SENS_THERMAL_WARNING_ERR_REASON_0_DGC_TW             = 0,
        DAPM_SENS_THERMAL_WARNING_ERR_REASON_MAX                  = 1
};

/* enum holding the reason of reported Mismatch Error for USV10.2 & USV10.3 */
enum DAPM_diag_mismatch_sens_err_reason_E
{
        DAPM_SENS_MISMATCH_ERR_REASON_0_DGC_MISMATCH              = 0,
        DAPM_SENS_MISMATCH_ERR_REASON_MAX                         = 1
};

/* enum holding the reason of reported TX CUR DECRE Error for USV10.2 & USV10.3 */
enum DAPM_diag_tx_cur_sens_err_reason_E
{
        DAPM_SENS_TX_CUR_DECRE_ERR_REASON_0_USFC_TX_OV_UV_CUR     = 0,
        DAPM_SENS_TX_CUR_DECRE_ERR_REASON_MAX                     = 1
};

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) && (F_DAS_ULSD_USV_3 == F_DAS_ON))
enum DAPM_diag_asic_hw_sens_err_reason_E
{
        DAPM_SENS_ASIC_HW_ERR_REASON_0_DGC_3V3_SUP_OV             = 0,
        DAPM_SENS_ASIC_HW_ERR_REASON_1_DGC_1V8_SUP_OV             = 1,
        DAPM_SENS_ASIC_HW_ERR_REASON_2_DGC_DRVC_FAILDET           = 2,
        DAPM_SENS_ASIC_HW_ERR_REASON_3_DGC_TX_NDMOS_FAILDET       = 3,
        DAPM_SENS_ASIC_HW_ERR_REASON_4_DGC_TX_CURR_FAILDET        = 4,
        DAPM_SENS_ASIC_HW_ERR_REASON_5_DGC_TX_NO_CURR_FAILDET     = 5,
        DAPM_SENS_ASIC_HW_ERR_REASON_6_DGC_RXN_INP_FAILDET        = 6,
        DAPM_SENS_ASIC_HW_ERR_REASON_7_DGC_RXP_INP_FAILDET        = 7,
        DAPM_SENS_ASIC_HW_ERR_REASON_8_DGC_RX_COMMO_FAILDET       = 8,
        DAPM_SENS_ASIC_HW_ERR_REASON_9_DGC_DSP_LBIST_FAILDET      = 9,
        DAPM_SENS_ASIC_HW_ERR_REASON_10_DGC_IREG_FAILDET          = 10,
        DAPM_SENS_ASIC_HW_ERR_REASON_11_DGC_CLP5V_IOC_FAILDET     = 11,
        DAPM_SENS_ASIC_HW_ERR_REASON_12_DGC_CTANK                 = 12,
        DAPM_SENS_ASIC_HW_ERR_REASON_13_DGC_LPM                   = 13,
        DAPM_SENS_ASIC_HW_ERR_REASON_14_DGC_DIG_RESET             = 14,
        DAPM_SENS_ASIC_HW_ERR_REASON_15_DGC_SM_POR_3V3            = 15,
        DAPM_SENS_ASIC_HW_ERR_REASON_16_DGC_SM_POR_1V8            = 16,
        DAPM_SENS_ASIC_HW_ERR_REASON_17_DGC_SM_VBG_OK             = 17,
        DAPM_SENS_ASIC_HW_ERR_REASON_18_DGC_SM_GND_LOST           = 18,
        DAPM_SENS_ASIC_HW_ERR_REASON_0_DGC_SM_DSP_UNCORR_ECC      = 0,
        DAPM_SENS_ASIC_HW_ERR_REASON_1_DGC_SM_DIG_RESET           = 1,
        DAPM_SENS_ASIC_HW_ERR_REASON_2_DGC_SM_POR_LPM_EN          = 2,
        DAPM_SENS_ASIC_HW_ERR_REASON_3_DGC_ST_POR_VSUP_RX         = 3,
        DAPM_SENS_ASIC_HW_ERR_REASON_4_DGC_ST_POR_VSUP_TX         = 4,
        DAPM_SENS_ASIC_HW_ERR_REASON_5_DGC_SM_POR_VDD15           = 5,
        DAPM_SENS_ASIC_HW_ERR_REASON_6_DGC_ST_POR_GND_LOST        = 6,
        DAPM_SENS_ASIC_HW_ERR_REASON_7_DGC_SM_OVER_VDD15          = 7,
        DAPM_SENS_ASIC_HW_ERR_REASON_8_DGC_SM_TXDRVC_DIAG_ST      = 8,
        DAPM_SENS_ASIC_HW_ERR_REASON_9_DGC_SM_TX_CLIMIT_ST        = 9,
        DAPM_SENS_ASIC_HW_ERR_REASON_10_DGC_SM_TXLD_DIAG_ST       = 10,
        DAPM_SENS_ASIC_HW_ERR_REASON_11_DGC_SM_POR_MBIST_FAIL     = 11,
        DAPM_SENS_ASIC_HW_ERR_REASON_12_DGC_SM_IN_FAIL_ST1        = 12,
        DAPM_SENS_ASIC_HW_ERR_REASON_13_DGC_SM_IN_FAIL_ST2        = 13,
        DAPM_SENS_ASIC_HW_ERR_REASON_14_DGC_SM_RX_CM_FAIL_ST      = 14,
        DAPM_SENS_ASIC_HW_ERR_REASON_15_DGC_SM_DSP_LBIST_FAILURE  = 15,
        DAPM_SENS_ASIC_HW_ERR_REASON_16_DGC_SM_BG_OK_N            = 16,
        DAPM_SENS_ASIC_HW_ERR_REASON_17_DGC_SM_DSP_NOT_READY      = 17,
        DAPM_SENS_ASIC_HW_ERR_REASON_18_DGC_ST_VSUP_RX_FAIL       = 18,
        DAPM_SENS_ASIC_HW_ERR_REASON_19_DGC_SM_TXPIN_DIAG_ST1     = 19,
        DAPM_SENS_ASIC_HW_ERR_REASON_20_DGC_SM_TXPIN_DIAG_ST2     = 20,
        DAPM_SENS_ASIC_HW_ERR_REASON_MAX                          = 21
};

#elif (F_DAS_ULSD_USV_2 == F_DAS_ON)
/* enum holding the reason of reported ASIC HW Error for USV10.2 */
enum DAPM_diag_asic_hw_sens_err_reason_E
{
        DAPM_SENS_ASIC_HW_ERR_REASON_0_DGC_3V3_SUP_OV             = 0,
        DAPM_SENS_ASIC_HW_ERR_REASON_1_DGC_1V8_SUP_OV             = 1,
        DAPM_SENS_ASIC_HW_ERR_REASON_2_DGC_DRVC_FAILDET           = 2,
        DAPM_SENS_ASIC_HW_ERR_REASON_3_DGC_TX_NDMOS_FAILDET       = 3,
        DAPM_SENS_ASIC_HW_ERR_REASON_4_DGC_TX_CURR_FAILDET        = 4,
        DAPM_SENS_ASIC_HW_ERR_REASON_5_DGC_TX_NO_CURR_FAILDET     = 5,
        DAPM_SENS_ASIC_HW_ERR_REASON_6_DGC_RXN_INP_FAILDET        = 6,
        DAPM_SENS_ASIC_HW_ERR_REASON_7_DGC_RXP_INP_FAILDET        = 7,
        DAPM_SENS_ASIC_HW_ERR_REASON_8_DGC_RX_COMMO_FAILDET       = 8,
        DAPM_SENS_ASIC_HW_ERR_REASON_9_DGC_DSP_LBIST_FAILDET      = 9,
        DAPM_SENS_ASIC_HW_ERR_REASON_10_DGC_IREG_FAILDET          = 10,
        DAPM_SENS_ASIC_HW_ERR_REASON_11_DGC_CLP5V_IOC_FAILDET     = 11,
        DAPM_SENS_ASIC_HW_ERR_REASON_12_DGC_CTANK                 = 12,
        DAPM_SENS_ASIC_HW_ERR_REASON_13_DGC_LPM                   = 13,
        DAPM_SENS_ASIC_HW_ERR_REASON_14_DGC_DIG_RESET             = 14,
        DAPM_SENS_ASIC_HW_ERR_REASON_15_DGC_SM_POR_3V3            = 15,
        DAPM_SENS_ASIC_HW_ERR_REASON_16_DGC_SM_POR_1V8            = 16,
        DAPM_SENS_ASIC_HW_ERR_REASON_17_DGC_SM_VBG_OK             = 17,
        DAPM_SENS_ASIC_HW_ERR_REASON_18_DGC_SM_GND_LOST           = 18,
        DAPM_SENS_ASIC_HW_ERR_REASON_MAX                          = 19
};

#elif (F_DAS_ULSD_USV_3 == F_DAS_ON)

/* enum holding the reason of reported ASIC HW Error for USV10.3 */
enum DAPM_diag_asic_hw_sens_err_reason_E
{
        DAPM_SENS_ASIC_HW_ERR_REASON_0_DGC_SM_DSP_UNCORR_ECC      = 0,
        DAPM_SENS_ASIC_HW_ERR_REASON_1_DGC_SM_DIG_RESET           = 1,
        DAPM_SENS_ASIC_HW_ERR_REASON_2_DGC_SM_POR_LPM_EN          = 2,
        DAPM_SENS_ASIC_HW_ERR_REASON_3_DGC_ST_POR_VSUP_RX         = 3,
        DAPM_SENS_ASIC_HW_ERR_REASON_4_DGC_ST_POR_VSUP_TX         = 4,
        DAPM_SENS_ASIC_HW_ERR_REASON_5_DGC_SM_POR_VDD15           = 5,
        DAPM_SENS_ASIC_HW_ERR_REASON_6_DGC_ST_POR_GND_LOST        = 6,
        DAPM_SENS_ASIC_HW_ERR_REASON_7_DGC_SM_OVER_VDD15          = 7,
        DAPM_SENS_ASIC_HW_ERR_REASON_8_DGC_SM_TXDRVC_DIAG_ST      = 8,
        DAPM_SENS_ASIC_HW_ERR_REASON_9_DGC_SM_TX_CLIMIT_ST        = 9,
        DAPM_SENS_ASIC_HW_ERR_REASON_10_DGC_SM_TXLD_DIAG_ST       = 10,
        DAPM_SENS_ASIC_HW_ERR_REASON_11_DGC_SM_POR_MBIST_FAIL     = 11,
        DAPM_SENS_ASIC_HW_ERR_REASON_12_DGC_SM_IN_FAIL_ST1        = 12,
        DAPM_SENS_ASIC_HW_ERR_REASON_13_DGC_SM_IN_FAIL_ST2        = 13,
        DAPM_SENS_ASIC_HW_ERR_REASON_14_DGC_SM_RX_CM_FAIL_ST      = 14,
        DAPM_SENS_ASIC_HW_ERR_REASON_15_DGC_SM_DSP_LBIST_FAILURE  = 15,
        DAPM_SENS_ASIC_HW_ERR_REASON_16_DGC_SM_BG_OK_N            = 16,
        DAPM_SENS_ASIC_HW_ERR_REASON_17_DGC_SM_DSP_NOT_READY      = 17,
        DAPM_SENS_ASIC_HW_ERR_REASON_18_DGC_ST_VSUP_RX_FAIL       = 18,
        DAPM_SENS_ASIC_HW_ERR_REASON_19_DGC_SM_TXPIN_DIAG_ST1     = 19,
        DAPM_SENS_ASIC_HW_ERR_REASON_20_DGC_SM_TXPIN_DIAG_ST2     = 20,
        DAPM_SENS_ASIC_HW_ERR_REASON_MAX                          = 21
};
#endif /* #if (F_DAS_ULSD_USV_2 == F_DAS_ON) - #elif (F_DAS_ULSD_USV_3 == F_DAS_ON) */

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) && (F_DAS_ULSD_USV_3 == F_DAS_ON))
enum DAPM_diag_eeprom_sens_err_reason_E
{
        DAPM_SENS_EEPROM_ERR_REASON_0_DGC_VALEO_EEPROM_CRC        = 0,
        DAPM_SENS_EEPROM_ERR_REASON_1_DGC_PARAM_OUT_OF_RANGE      = 1,
        DAPM_SENS_EEPROM_ERR_REASON_2_DGC_INV_SENS_TYPE           = 2,
        DAPM_SENS_EEPROM_ERR_REASON_3_DGC_ONSEMI_EEPROM_CRC       = 3,
        DAPM_SENS_EEPROM_ERR_REASON_0_DGC_SM_FLASH_NVM_CRC        = 4,
        DAPM_SENS_EEPROM_ERR_REASON_3_DGC_SM_VICTORY1_NVM_CRC     = 5,
        DAPM_SENS_EEPROM_ERR_REASON_4_DGC_SM_VICTORY2_NVM_CRC     = 6,
        DAPM_SENS_EEPROM_ERR_REASON_5_DGC_SM_UNCORR_ECC_ERR       = 7,
        DAPM_SENS_EEPROM_ERR_REASON_6_DGC_SM_NVM_PROG_FAIL        = 8,
        DAPM_SENS_EEPROM_ERR_REASON_7_DGC_SM_CRC_ERR_MEM          = 9,
        DAPM_SENS_EEPROM_ERR_REASON_MAX                           = 10
};

#elif (F_DAS_ULSD_USV_2 == F_DAS_ON)
/* enum holding the reason of reported EEPROM Error for USV10.2 */
enum DAPM_diag_eeprom_sens_err_reason_E
{
        DAPM_SENS_EEPROM_ERR_REASON_0_DGC_VALEO_EEPROM_CRC        = 0,
        DAPM_SENS_EEPROM_ERR_REASON_1_DGC_PARAM_OUT_OF_RANGE      = 1,
        DAPM_SENS_EEPROM_ERR_REASON_2_DGC_INV_SENS_TYPE           = 2,
        DAPM_SENS_EEPROM_ERR_REASON_3_DGC_ONSEMI_EEPROM_CRC       = 3,
        DAPM_SENS_EEPROM_ERR_REASON_MAX                           = 4
};

#elif (F_DAS_ULSD_USV_3 == F_DAS_ON)

/* enum holding the reason of reported EEPROM Error for USV10.3 */
enum DAPM_diag_eeprom_sens_err_reason_E
{
        DAPM_SENS_EEPROM_ERR_REASON_0_DGC_SM_FLASH_NVM_CRC        = 0,
        DAPM_SENS_EEPROM_ERR_REASON_1_DGC_PARAM_OUT_OF_RANGE      = 1,
        DAPM_SENS_EEPROM_ERR_REASON_2_DGC_INV_SENS_TYPE           = 2,
        DAPM_SENS_EEPROM_ERR_REASON_3_DGC_SM_VICTORY1_NVM_CRC     = 3,
        DAPM_SENS_EEPROM_ERR_REASON_4_DGC_SM_VICTORY2_NVM_CRC     = 4,
        DAPM_SENS_EEPROM_ERR_REASON_5_DGC_SM_UNCORR_ECC_ERR       = 5,
        DAPM_SENS_EEPROM_ERR_REASON_6_DGC_SM_NVM_PROG_FAIL        = 6,
        DAPM_SENS_EEPROM_ERR_REASON_7_DGC_SM_CRC_ERR_MEM          = 7,
        DAPM_SENS_EEPROM_ERR_REASON_MAX                           = 8
};
#endif /* #if (F_DAS_ULSD_USV_2 == F_DAS_ON) - #elif (F_DAS_ULSD_USV_3 == F_DAS_ON) */

/* enum holding the reason of reported Communication Safety Error for USV10.2 & USV10.3 */
enum DAPM_diag_comm_safety_sens_err_reason_E
{
        DAPM_SENS_COMM_SAFETY_ERR_REASON_0_DGC_GENERAL_SF         = 0,
        DAPM_SENS_COMM_SAFETY_ERR_REASON_MAX                      = 1
};
#endif


/**
 * Interface diagnosis error IDs reported to P1.
 */
enum DAPM_diag_if_err_E
{
    DAPM_IF_ERR_ID_INTEG          = 0,      /**< Integration error */
    DAPM_IF_ERR_ID_TIMEOUT        = 1,      /**< Timeout error */
    DAPM_IF_ERR_ID_SPI_ERROR      = 2,      /**< SPI error: SPIERR, KAC_Master err, LAC_Slave err, SPI_CRC err */
    DAPM_IF_ERR_ID_TSD            = 3,       /**< Thermal shut-down (from master) err (TSD) */
    DAPM_IF_ERR_ID_TW             = 4,       /**< Thermal warning err (TW) */
    DAPM_IF_ERR_ID_EXT_SUPPLY_UV  = 5,       /**< UPID external supply under-voltage err: VSUPUV,VIOUV*/
    DAPM_IF_ERR_ID_EXT_SUPPLY_OV  = 6,       /**< UPID external supply over-voltage err:  VSUPOV,VIOOV*/
    DAPM_IF_ERR_ID_GNDL           = 7,       /**< UPID GNDx loss (GNDL) */
    DAPM_IF_ERR_ID_INTERN_UV      = 8,       /**< UPID internal under-voltage err: VDDUV, VDDA1UV, VDDA2UV,
                                                  VDIGUV, VDDAUV */
    DAPM_IF_ERR_ID_INTERN_OV      = 9,       /**< UPID internal over-voltage err: VDDOV, VDDA1OV, VDDA2OV, VDIGOV */
    DAPM_IF_ERR_ID_INTERN_HW      = 10,      /**< UPID internal hw err: power-on reset (HWR),
                                                  OSC frequency too low (OSCFAIL) */
    DAPM_IF_ERR_ID_EXT_CLK        = 11,       /**< External clock fail err: OSCLCK_FAIL (OSCLCK_FAIL) */
    DAPM_IF_ERR_ID_SHORT_TO_BAT1  = 12,       /**< UPID short to battery 1 err: Data1 over-current top (OVC1T) */
    DAPM_IF_ERR_ID_SHORT_TO_GND1  = 13,       /**< UPID short to ground 1 err:  Data1 over-current bottom (OVC1B) */
    DAPM_IF_ERR_ID_SHORT_TO_BAT2  = 14,       /**< UPID short to battery 2 err: Data1 over-current top (OVC2T) */
    DAPM_IF_ERR_ID_SHORT_TO_GND2  = 15,       /**< UPID short to ground 2 err:  Data1 over-current bottom (OVC2B) */
    DAPM_IF_ERR_ID_MAX            = 16        /**< Max. number of interface errors*/
};





enum DAPM_diag_sens_err_usv2_E
{
    DAPM_USV2_SENS_ERR_ID_SENS_DISC     = 0,    /**< Sensor disconnected, FRAME_TO err id */
    DAPM_USV2_SENS_ERR_ID_INTERNAL      = 1,    /**< Sensor internal error:
                                              The CRM/PDCM response is received but the PDCM/CRM
                                              response is missing (E07b electrical pulse)*/
    DAPM_USV2_SENS_ERR_ID_MEMBRANE      = 2,    /**< Sensor membrane err id */
    DAPM_USV2_SENS_ERR_ID_CFG           = 3,    /**< Sensor cfg error id: DSI3 config CRC error, Diag Mode CRC err*/
    DAPM_USV2_SENS_ERR_ID_DSI3          = 4,    /**< Sensor DSI-3 error: DSI3 communication CRC err, PDCM/CRM CRC err,
                                                                    Invalid command or slave address err, symbol err,
                                                                    RX_TO err, DSI3 CRC err and invalid data (set access pointer and read sens id) */
    DAPM_USV2_SENS_ERR_ID_DSI3_DATA     = 5,    /**< Sensor DSI-3 data error: Early or Late Read err, PDCM_KAC err*/
    DAPM_USV2_SENS_ERR_ID_TSD           = 6,    /**< Sensor Diag. thermal shutdown error id */
    DAPM_USV2_SENS_ERR_ID_TW            = 7,    /**< Sensor Diag. thermal warning error id */

    DAPM_USV2_SENS_ERR_ID_MISMATCH      = 8,    /**< Mismatch sensor error id*/
    DAPM_USV2_SENS_ERR_ID_TX_CUR_DECRE  = 9,    /**< Sensor tx current decreased:
                                                Sensor Diag. under-voltage or over-voltage (DIAG_UV_OV)
                                               (VSUP_OV and VSUP_TX_LOW) FOV decreased*/
    DAPM_USV2_SENS_ERR_ID_ASIC_HW       = 10,   /**< Sensor ASIC HW error: 3v3_sup_ov, 1v8_sup_ov, DIG_RESET, DRVC_FAILDET,
                                                TX_NDMOS_FAILDET, TX_CURR_FAILDET, TX_NO_CURR_FAILDET, RXN_INP_FAILDET,
                                                RX_INP_FAILDET, RX_COMMO_FAILDET, DSP_LBIST_FAILDET*/
    DAPM_USV2_SENS_ERR_ID_EEPROM        = 11,   /**< Sensor EEPROM err: VALEO_EEPROM CRC Error (EEPROM_CRC), CS_OUT_OF_RANGE,
                                               LS_OUT_OF_RANGE, RS_OUT_OF_RANGE, C0_OUT_OF_RANGE, LP_OUT_OF_RANGE,
                                               EEPROM_PROG_FAIL, ONSEMI_EEPROM_CRC*/
    DAPM_USV2_SENS_ERR_ID_COMM_SAFETY   = 12,   /**< Sensor Communication Safety error due to general safety flag
                                                       without detailed safety flag error*/
    DAPM_USV2_SENS_ERR_ID_MAX           = 13   /**< Usv maximum sensor error Id. */
};

/**
 * Interface diagnosis error IDs reported to P1.
 */
enum DAPM_diag_if_err_usv2_E
{
    DAPM_USV2_IF_ERR_ID_INTEG          = 0,      /**< Integration error */
    DAPM_USV2_IF_ERR_ID_TIMEOUT        = 1,      /**< Timeout error */
    DAPM_USV2_IF_ERR_ID_SPI_ERROR      = 2,      /**< SPI error: SPIERR, KAC_Master err, LAC_Slave err, SPI_CRC err */
    DAPM_USV2_IF_ERR_ID_TSD            = 3,       /**< Thermal shut-down (from master) err (TSD) */
    DAPM_USV2_IF_ERR_ID_TW             = 4,       /**< Thermal warning err (TW) */
    DAPM_USV2_IF_ERR_ID_EXT_SUPPLY_UV  = 5,       /**< UPID external supply under-voltage err: VSUPUV,VIOUV*/
    DAPM_USV2_IF_ERR_ID_EXT_SUPPLY_OV  = 6,       /**< UPID external supply over-voltage err:  VSUPOV,VIOOV*/
    DAPM_USV2_IF_ERR_ID_GNDL           = 7,       /**< UPID GNDx loss (GNDL) */
    DAPM_USV2_IF_ERR_ID_INTERN_UV      = 8,       /**< UPID internal under-voltage err: VDDUV, VDDA1UV, VDDA2UV,
                                                  VDIGUV, VDDAUV */
    DAPM_USV2_IF_ERR_ID_INTERN_OV      = 9,       /**< UPID internal over-voltage err: VDDOV, VDDA1OV, VDDA2OV, VDIGOV */
    DAPM_USV2_IF_ERR_ID_INTERN_HW      = 10,      /**< UPID internal hw err: power-on reset (HWR),
                                                  OSC frequency too low (OSCFAIL) */
    DAPM_USV2_IF_ERR_ID_EXT_CLK        = 11,       /**< External clock fail err: OSCLCK_FAIL (OSCLCK_FAIL) */
    DAPM_USV2_IF_ERR_ID_SHORT_TO_BAT1  = 12,       /**< Sensor short to battery 1 err: Data1 over-current top (OVCR1T) */
    DAPM_USV2_IF_ERR_ID_SHORT_TO_GND1  = 13,       /**< Sensor short to ground 1 err:  Data1 over-current bottom (OVCR1B) */
    DAPM_USV2_IF_ERR_ID_SHORT_TO_BAT2  = 14,       /**< Sensor short to battery 2 err: Data1 over-current top (OVCR2T) */
    DAPM_USV2_IF_ERR_ID_SHORT_TO_GND2  = 15,       /**< Sensor short to ground 2 err:  Data1 over-current bottom (OVCR2B) */


    DAPM_USV2_IF_ERR_ID_PWR_SWITCH_OVC1 = 16,     /**< UPID power switch over current for channel 1: OVCPW1 */
    DAPM_USV2_IF_ERR_ID_PWR_SWITCH_OVC2 = 17,     /**< UPID power switch over current for channel 2: OVCPW1 */
    DAPM_USV2_IF_ERR_ID_BST_UV          = 18,     /**< BOOSTER under voltage error: VBSTUV */
    DAPM_USV2_IF_ERR_ID_BST_OV          = 19,     /**< BOOSTER over voltage error: VBSTOV */
    DAPM_USV2_IF_ERR_ID_BST_HW_FAILURE  = 20,     /**< BOOSTER HW Failure: BST_FBFAIL, BSTFAIL */
    DAPM_USV2_IF_ERR_ID_ADDR_FAILURE1   = 21,     /**< Addressing failure - DSI3 group 1 */
    DAPM_USV2_IF_ERR_ID_ADDR_FAILURE2   = 22,     /**< Addressing failure - DSI3 group 2 */
    DAPM_USV2_IF_ERR_ID_GRP_MISMATCH1   = 23,    /**<  Mismatch error - DSI3 group 1 */
    DAPM_USV2_IF_ERR_ID_GRP_MISMATCH2   = 24,    /**<  Mismatch error - DSI3 group 2 */

    DAPM_USV2_IF_ERR_ID_MAX             = 25        /**< Max. number of interface errors*/
};

/**
 * Interface diagnosis error IDs reported to P1.
 */
enum DAPM_diag_if_err_usv3_E
{
    DAPM_USV3_IF_ERR_ID_INTEG          = 0,      /**< Integration error */
    DAPM_USV3_IF_ERR_ID_TIMEOUT        = 1,      /**< Timeout error */
    DAPM_USV3_IF_ERR_ID_SPI_ERROR      = 2,      /**< SPI error: SPIERR, KAC_Master err, LAC_Slave err, SPI_CRC err */
    DAPM_USV3_IF_ERR_ID_TSD            = 3,       /**< Thermal shut-down (from master) err (TSD) */
    DAPM_USV3_IF_ERR_ID_TW             = 4,       /**< Thermal warning err (TW) */
    DAPM_USV3_IF_ERR_ID_EXT_SUPPLY_UV  = 5,       /**< UPID external supply under-voltage err: VSUPUV,VIOUV*/
    DAPM_USV3_IF_ERR_ID_EXT_SUPPLY_OV  = 6,       /**< UPID external supply over-voltage err:  VSUPOV,VIOOV*/
    DAPM_USV3_IF_ERR_ID_GNDL           = 7,       /**< UPID GNDx loss (GNDL) */
    DAPM_USV3_IF_ERR_ID_INTERN_UV      = 8,       /**< UPID internal under-voltage err: VDDUV, VDDA1UV, VDDA2UV,
                                                  VDIGUV, VDDAUV */
    DAPM_USV3_IF_ERR_ID_INTERN_OV      = 9,       /**< UPID internal over-voltage err: VDDOV, VDDA1OV, VDDA2OV, VDIGOV */
    DAPM_USV3_IF_ERR_ID_INTERN_HW      = 10,      /**< UPID internal hw err: power-on reset (HWR),
                                                  OSC frequency too low (OSCFAIL) */
    DAPM_USV3_IF_ERR_ID_EXT_CLK        = 11,       /**< External clock fail err: OSCLCK_FAIL (OSCLCK_FAIL) */
    DAPM_USV3_IF_ERR_ID_SHORT_TO_BAT1  = 12,       /**< Sensor short to battery 1 err: Data1 over-current top (OVCR1T) */
    DAPM_USV3_IF_ERR_ID_SHORT_TO_GND1  = 13,       /**< Sensor short to ground 1 err:  Data1 over-current bottom (OVCR1B) */
    DAPM_USV3_IF_ERR_ID_SHORT_TO_BAT2  = 14,       /**< Sensor short to battery 2 err: Data1 over-current top (OVCR2T) */
    DAPM_USV3_IF_ERR_ID_SHORT_TO_GND2  = 15,       /**< Sensor short to ground 2 err:  Data1 over-current bottom (OVCR2B) */


    DAPM_USV3_IF_ERR_ID_PWR_SWITCH_OVC1 = 16,     /**< UPID power switch over current for channel 1: OVCPW1 */
    DAPM_USV3_IF_ERR_ID_PWR_SWITCH_OVC2 = 17,     /**< UPID power switch over current for channel 2: OVCPW1 */
    DAPM_USV3_IF_ERR_ID_BST_UV          = 18,     /**< BOOSTER under voltage error: VBSTUV */
    DAPM_USV3_IF_ERR_ID_BST_OV          = 19,     /**< BOOSTER over voltage error: VBSTOV */
    DAPM_USV3_IF_ERR_ID_BST_HW_FAILURE  = 20,     /**< BOOSTER HW Failure: BST_FBFAIL, BSTFAIL */
    DAPM_USV3_IF_ERR_ID_ADDR_FAILURE1   = 21,     /**< Addressing failure - DSI3 group 1 */
    DAPM_USV3_IF_ERR_ID_ADDR_FAILURE2   = 22,     /**< Addressing failure - DSI3 group 2 */
    DAPM_USV3_IF_ERR_ID_NVM_CRC         = 23,    /**<  MASTER ASIC NVM CRC Error */
    DAPM_USV3_IF_ERR_ID_GRP_MISMATCH1   = 24,    /**<  Mismatch error - DSI3 group 1 */
    DAPM_USV3_IF_ERR_ID_GRP_MISMATCH2   = 25,    /**<  Mismatch error - DSI3 group 2 */

    DAPM_USV3_IF_ERR_ID_MAX             = 26        /**< Max. number of interface errors*/
};

/* Defining Max Sensor Error IDs for any sensor type */
#define DAPM_SENS_ERR_ID_TOTAL DAPM_SENS_ERR_ID_MAX
/* Defining Max Interface Error IDs for any MASTER ASIC type */
#define DAPM_IF_ERR_ID_TOTAL DAPM_USV3_IF_ERR_ID_MAX

/**
 * Internal Interface diagnosis error IDs NOT reported to P1.
 */
enum DAPM_diag_internal_if_err_E
{
    /* UPID overall HW error */
    DAPM_INT_IF_ERR_ID_UPID_HW_ERROR           = 0,     /** Overall HW error status (OR of all HW flags) */

    DAPM_INT_IF_ERR_ID_UPID_OVCR1T             = 1,     /** Short to battery of the line between the ECU and MUX (front bumper)*/
    DAPM_INT_IF_ERR_ID_UPID_OVCR1B             = 2,     /** Short to ground of the line between the ECU and MUX (front bumper)*/
    DAPM_INT_IF_ERR_ID_UPID_OVCR2T             = 3,     /** Short to battery of the line between the ECU and MUX (rear bumper)*/
    DAPM_INT_IF_ERR_ID_UPID_OVCR2B             = 4,     /** Short to ground of the line between the ECU and MUX (rear bumper)*/
    DAPM_INT_IF_ERR_ID_NOT_USED_1              = 5,     /** not used*/
    DAPM_INT_IF_ERR_ID_MAX                     = 6
};

/**
 * Sensor misalignment states.
 */
enum DAPM_sens_misalignment_state_E
{
    DAPM_SENSOR_MISALIGNMENT_STATE_UNKNOWN      = 0,  /* Sensor Misalignment state Unknown */
    DAPM_SENSOR_MISALIGNMENT_STATE_ALIGNED      = 1,  /* Sensor Misalignment state Aligned */
    DAPM_SENSOR_MISALIGNMENT_STATE_MISALIGNED   = 2   /* Sensor Misalignment state Misaligned */
};

/**
 * Sensor and Interface error de-bouncing configuration.
 */
struct DAPM_diag_err_deb_cfg_S
{
    /**
     * Error id.
     */
    u8 err_index;
    /**
     * The maximum de-bouncing threshold.
     */
    u8 debounce_thresh;
    /**
     * When error occurs the de-bouncing counter is increase with this step value.
     */
    u8 increase_step;
    /**
     * When error is tested and not present the de-bouncing counter is decrease with this step value.
     */
    u8 decrease_step;
};

/**
 * The Degradation information - Ice, mud, temporary membrane blockage
 */
enum DAPM_uls_degradation_types_E
{
    DAPM_ULS_SENS_NO_BLOCKAGE = 0,
    DAPM_ULS_SENS_BLOCK_ICE_MUD,
    DAPM_ULS_SENS_BLOCK_FING_BROKEN,
    DAPM_ULS_SENS_BLOCK_CONST_ECHO,
    DAPM_ULS_SENS_BLOCK_BROKEN,
    DAPM_ULS_SENS_OTC_BLOCKAGE,
    /* Insert new diagnosis types here */
    DAPM_ULS_DEGRAD_TYPES_MAX
};

/*********************************************************************************/
/********************Diagnostic interfaces: pulling mode **************************/
/*********************************************************************************/
#if (F_DAS_USV_DIAG_PULL_INTERFACE == F_DAS_ON)
/**
 * Diagnostic reported error status
 * */
enum DAPM_diag_status_E
{
    DAPM_ERR_UNKNOWN = 0,
    DAPM_ERR_UNDEBOUNCED_PRESENT,
    DAPM_ERR_PRESENT,
    DAPM_ERR_WAS_PRESENT,
    DAPM_NO_ERR
};

/**
 * The Noise information
 */
enum DAPM_diag_noise_types_E
{
    DAPM_HEAVY_DISTURB_NOISE = 0, /* not filled for raw data only FI*/
    DAPM_LIGHT_DISTURB_NOISE,     /* not filled for raw data only FI*/
    DAPM_SPORADIC_DISTURB_NOISE,  /* not filled for raw data only FI*/
    DAPM_ACUST_HEAVY_NOISE,       /* not filled for raw data only FI*/
    DAPM_USE_ONLY_CHIRP_NOISE,
    DAPM_NOISE_TYPES_MAX
};

/**
 *  System availability status.
 */
enum DAPM_diag_sys_availability_E
{
    DAPM_SYS_PDC_ONLY = 0,
    DAPM_SYS_NO_OPERATION,
    DAPM_SYS_AVAIL_TYPES_MAX
};

/**
 * Sensor error status
 * */
struct DAPM_diag_sens_err_S
{
    enum DAPM_diag_status_E err_status[DAPM_SENS_ERR_ID_MAX];
};

/**
 * Interface (upid) error status
 * */

struct DAPM_diag_intf_err_S
{
    enum DAPM_diag_status_E err_status[DAPM_IF_ERR_ID_MAX];
};

/**
 * Sensor blindness error status
 * */
struct DAPM_diag_blindness_S
{
    enum DAPM_diag_status_E err_status[DAPM_ULS_DEGRAD_TYPES_MAX];
};

/**
 * Sensor noise error status
 * */
struct DAPM_diag_noise_S
{
    enum DAPM_diag_status_E err_status[DAPM_NOISE_TYPES_MAX];
};

/**
 * System availability status
 * */
struct DAPM_diag_sys_availability_S
{
    enum DAPM_diag_status_E err_status[DAPM_SYS_AVAIL_TYPES_MAX];
};

/**
 * Diagnostic status interface.
 * Per sensor: sensor and blindness errors;
 * Per group : noise errors and system availability;
 * Per UPID  : interface errors;
 * Per system: DAPM error state.
 * */
struct DAPM_diagnostics_S
{
    struct DAPM_diag_sens_err_S         sensor[ULS_CFG_SENS_MAX];
    struct DAPM_diag_intf_err_S         intf[ULS_MAX_NUM_OF_UPIDS];
    struct DAPM_diag_blindness_S        blind[ULS_CFG_SENS_MAX];
    struct DAPM_diag_noise_S            noise[ULS_CFG_GROUPS_MAX];
    struct DAPM_diag_sys_availability_S system_availability[ULS_CFG_GROUPS_MAX];
    enum DAPM_diag_status_E             dapm_state;
};

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/**
 * Function gets the USV diagnostic interface.
 * The diagnostic interface contains the sensor and interface errors,
 * the blindness and noise information, the system availability and the DAPM state.
 * \return pointer to the diagnostic interface
 */
const struct DAPM_diagnostics_S* DAPM_GetUSVDiagnosticsData(void);

#else

#if (F_DAS_ULSD_USV_1 == F_DAS_ON)

/**
 * Reports sensor errors to the application.
 * This function will be called for tested errors independent if the error was detected or not.
 * \param[in]  group_id               The sensor group ID
 * \param[in]  error_id               The error ID
 * \param[in]  tested_sens_bitmask    Tested sensor error bitmask. Bit set indicates that the error was tested on the particular sensor
                                      otherwise the sensor error was not tested
 * \param[in]  sens_bitmask           Sensor bitmask. Bit set indicates that the error was detected on the particular sensor
 *                                    otherwise no error detected on the particular sensor.
 */
extern void XDAPM_ReportSensError(u8 group_id, enum DAPM_diag_sens_err_E error_id, u8 tested_sens_bitmask, u8 sens_bitmask);


#endif

#if (F_DAS_ULS_USV_MASTER_ASIC_1 == F_DAS_ON)
/**
 * Reports interface errors to the application.
 * This function will be called for tested errors independent of if the error was detected or not.
 * \param[in]   upid_id         The UPID DSI3 master ID
 * \param[in]   error_id        The error ID
 * \param[in]   is_detected     The flag indicating if an error was detected or not.
 */
extern void XDAPM_ReportIfError(u8 upid_id, enum DAPM_diag_if_err_E error_id, bool_T is_detected);

#endif

#if ((F_DAS_ULSD_USV_2 == F_DAS_ON) || (F_DAS_ULSD_USV_3 == F_DAS_ON))

/**
 * Reports sensor errors to the application.
 * This function will be called for tested errors independent if the error was detected or not.
 * \param[in]  group_id               The sensor group ID
 * \param[in]  error_id               The error ID
 * \param[in]  tested_sens_bitmask    Tested sensor error bitmask. Bit set indicates that the error was tested on the particular sensor
                                      otherwise the sensor error was not tested
 * \param[in]  sens_bitmask           Sensor bitmask. Bit set indicates that the error was detected on the particular sensor
 *                                    otherwise no error detected on the particular sensor.
 * \param[in] error_reasons_arr       pointer to array of u32 which has the error reason musk for the current (error_id)
 * \param[in] reasons_arr_size        the size of (error_reasons_arr) array
 *
 */
extern void XDAPM_ReportSensErrorUsv2(u8 group_id, enum DAPM_diag_sens_err_usv2_E error_id, u8 tested_sens_bitmask, u8 sens_bitmask, u32* error_reasons_arr, u8 reasons_arr_size);

#endif

#if (F_DAS_ULS_USV_MASTER_ASIC_2 == F_DAS_ON)
/**
 * Reports interface errors to the application.
 * This function will be called for tested errors independent of if the error was detected or not.
 * \param[in]   upid_id         The UPID DSI3 master ID
 * \param[in]   error_id        The error ID
 * \param[in]   is_detected     The flag indicating if an error was detected or not.
 */
extern void XDAPM_ReportIfErrorUsv2(u8 upid_id, enum DAPM_diag_if_err_usv2_E error_id, bool_T is_detected);

#endif

#if (F_DAS_ULS_USV_MASTER_ASIC_3 == F_DAS_ON)
/**
 * Reports interface errors to the application.
 * This function will be called for tested errors independent of if the error was detected or not.
 * \param[in]   upid_id         The UPID DSI3 master ID
 * \param[in]   error_id        The error ID
 * \param[in]   is_detected     The flag indicating if an error was detected or not.
 */
extern void XDAPM_ReportIfErrorUsv3(u8 upid_id, enum DAPM_diag_if_err_usv3_E error_id, bool_T is_detected);

#endif

#if (F_DAS_ULS_ISO_HEALTH_INTERFACE == F_DAS_ON)
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
/**
 * @brief Provides the reliability status of the ULS odometry data.
 * @details This function evaluates and returns a flag indicating whether the 
 * current odometry data from the ULS block is reliable for downstream consumption.
 * @req{, }
 * @return bool_T Returns TRUE if the odometry data is reliable, FALSE otherwise.
 * @requirements
 * @req{, }
 * \note (only available if FUN block is not running in this context)
 */
extern bool_T XDIUS_UlsGetOdomReliabilityFlag(void);
#endif /* F_DAS_ODOMETRY_1 || F_DAS_EXTERNAL_ODOMETRY_1 */


/**
 * @brief Provides the validity status of the ULS Ambient Temperature data.
 * @details This function returns a flag indicating whether the ambient temperature 
 * signal is valid or not.
 * @req{, }
 * @return bool_T Returns TRUE if the ambient temperature signal is valid, FALSE otherwise.
 * @requirements
 * @req{, }
 * \note (only available if FUN block is not running in this context)
 */
extern bool_T XDIUS_UlsGetAmbientTempValidityFlag(void);
#endif /* F_DAS_ULS_ISO_HEALTH_INTERFACE */

/**
 * System availability interface
 */
enum DAPM_sys_availability_E
{
    DAPM_SYS_NORMAL = 0,
    DAPM_SYS_PDC_ONLY,
    DAPM_SYS_NO_OPERATION,
    DAPM_SYS_PARTIAL_OPERATION,
    DAPM_SYS_AVAIL_MAX
};

#endif/*#if (F_DAS_USV_DIAG_PULL_INTERFACE == F_DAS_ON)*/


#if (F_DAS_ULS_USV_ERR_SUPPRESS_1 == F_DAS_ON)
/**
 * Gets the current Low Voltage Power status of the sensors. 1 means,
 * corresponding sensor has low voltage, 0 means sensor is powered on correctly.
 * \return physical sensor mask with power on / off status.
 */
extern u32 XDAPM_GetSensPowLowVoltStatus(void);

/**
 * Gets the current High Voltage Power status of the sensors. 1 means,
 * corresponding sensor has high voltage, 0 means sensor is powered on correctly.
 * \return physical sensor mask with power on / off status.
 */
extern u32 XDAPM_GetSensPowHighVoltStatus(void);


extern u32 XDAPM_GetSensorPowerStatus(void);

#endif


#  if (F_DAS_USV_COMM_FAILURE_CNT_1 == F_DAS_ON)
/**
 * Interface used to report the communication failure to the application.
 * The included errors are : DSI3 communication CRC (CRM/PDCM), Invalid command (CRM/PDCM), Symbol error, Rx timeout,
 * internal DSI3  RCM/PDCM CRC, Invalid data (Access pointer validation).
 *
 * \param[out] phys_sens_id   the physical sensor id (range [0..11] FSL = 0; RSR = 6; RSL =11)
 * \param[out] is_consecutive indicates if the error occurred in the previous measurement (consecutive error)
 * \param[out] meas_cnt       absolute measurement counter (total number of the measurements in a power cycle;
 *                            the counter does not overflow; it is for calculating the error rate)
 */
extern void XDAPM_ReportSensCommFailure(u8 phys_sens_id, bool_T is_consecutive, u32 abs_meas_cnt);
#  endif

#ifdef __cplusplus
}
#endif

#endif  /* I_DAPM_DIAG_H */
