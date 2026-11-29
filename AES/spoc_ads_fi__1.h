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

#ifndef I_SPOC_ADS_FI_H
#define I_SPOC_ADS_FI_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif
/******************************************************************************/
/*  Note: This file shall be included only after inclusion of tmp_pdf.h       */
/******************************************************************************/


/* ********** Start: List of FIs ********** 
    F_AD_ACC_CURVES
    F_AD_ACC_PEDESTRIANS
    F_AD_ACC_ROAD_NODES
    F_AD_ACC_SPEED_LIMITS
    F_AD_ACC_UNDERTAKE_PREV
    F_AD_AEB_INPUT
    F_AD_CONSTRUCTION_AREA
    F_AD_CROSSING_TARGETS
    F_AD_DRSM_FUNCTION
    F_AD_EMER_FUNCTIONS
    F_AD_EXT_ALCD
    F_AD_EXT_DMS
    F_AD_EXT_TRAFFIC_RULES
    F_AD_EXT_TRAFFIC_SIGNS
    F_AD_FUSA_LATERAL
    F_AD_FUSA_LONG
    F_AD_HOD_FUNCTION
    F_AD_HOD_NN_ALGO
    F_AD_INTERNAL_HMI
    F_AD_INT_ALCD
    F_AD_INT_TRAFFIC_RULES
    F_AD_LANE_BACKTRACKING
    F_AD_LATERAL_CONTROL
    F_AD_LATERAL_FUNCTIONS
    F_AD_LONG_CONTROL
    F_AD_LONG_TARGETS
    F_AD_LOT_TORQUE_CTRL
    F_AD_MAP_FUSION
    F_AD_ONCD_INFO
    F_AD_ROUTE_PLANNING
    F_AD_SHIFT_IN_LANE
    F_AD_SLCA_FUNCTION
    F_AD_VEH_FOLLOW
    F_DAS_ADSP_PLATFORM_1
    A_AD_EMOD_MAX_NUM_OBJECTS
   **********   End: List of FIs ********** */

/* FIs as a list stored in the compressed form */
static const u8 spoc_ads_compressed_fi[] = { /* 282 bytes (uncompressed 674 bytes) */
     0x78, 0x9c, 0x6d, 0x91, 0x41, 0x76, 0xc3, 0x20, 0x0c, 0x44, 0x2f, 0x94, 0x4d, 0x8f, 0x20, 0x83,
     0xb0, 0x69, 0x40, 0x72, 0x85, 0x48, 0xb3, 0xd3, 0xfd, 0x6f, 0x51, 0x88, 0xb1, 0xe3, 0xfa, 0x65,
     0xc7, 0x7c, 0x06, 0x69, 0x24, 0x82, 0x81, 0x37, 0x70, 0xce, 0x5c, 0x95, 0x07, 0x96, 0x5b, 0xd8,
     0xf5, 0x8a, 0x1e, 0x8b, 0x4a, 0x04, 0x3a, 0x41, 0xe1, 0x76, 0x20, 0xf6, 0x67, 0x63, 0x59, 0x11,
     0xbd, 0xa5, 0x98, 0xa3, 0x9e, 0x68, 0x25, 0x8f, 0xa2, 0x70, 0x47, 0x5b, 0x05, 0x1f, 0x83, 0xe3,
     0x64, 0x91, 0xd6, 0xaa, 0x9b, 0x74, 0x4c, 0xad, 0x41, 0x75, 0x1a, 0x99, 0x0c, 0x04, 0x61, 0x60,
     0xe1, 0x52, 0x22, 0xcd, 0xa6, 0x20, 0x33, 0xee, 0x35, 0xbd, 0x94, 0x6c, 0xa1, 0xd2, 0xcb, 0xbd,
     0x21, 0xcc, 0x28, 0x07, 0x1a, 0x36, 0x7c, 0xaa, 0x41, 0x72, 0xfe, 0xad, 0x7c, 0x3e, 0x5d, 0xa9,
     0x40, 0x08, 0xb1, 0xcd, 0x51, 0x13, 0x7e, 0xc0, 0x25, 0xce, 0x7b, 0xa1, 0x50, 0x0b, 0x58, 0x02,
     0x45, 0x81, 0x74, 0x26, 0x4c, 0xf3, 0x26, 0x17, 0xf6, 0x97, 0x3c, 0x9d, 0x50, 0x9b, 0x24, 0xcd,
     0xbc, 0x81, 0x48, 0xed, 0x39, 0x41, 0xb2, 0x25, 0xc7, 0x83, 0x9c, 0xe2, 0x75, 0xf5, 0x21, 0x51,
     0x02, 0x42, 0x9b, 0xc0, 0xdd, 0xdb, 0x9d, 0xbb, 0xc7, 0xbd, 0xe1, 0x08, 0xd3, 0xd7, 0xa6, 0xc2,
     0xe9, 0x3f, 0xbc, 0xac, 0xa1, 0xc7, 0xbc, 0x18, 0xf9, 0xba, 0xd1, 0xc4, 0xad, 0x3b, 0xcb, 0x4f,
     0x45, 0x73, 0x2a, 0xc3, 0x96, 0x61, 0xed, 0x83, 0x1e, 0x33, 0x31, 0xb9, 0x9e, 0x33, 0x8c, 0x89,
     0x84, 0xab, 0xb6, 0x1f, 0x6d, 0x09, 0xe9, 0xc8, 0x55, 0x96, 0x18, 0xb4, 0x79, 0x5e, 0xb9, 0x07,
     0x4a, 0x0e, 0x2e, 0xcb, 0x79, 0xe0, 0x62, 0x81, 0x53, 0xe2, 0xdf, 0xa6, 0x3d, 0x94, 0xc6, 0xca,
     0xda, 0x2b, 0x69, 0x60, 0xc9, 0xf6, 0x75, 0x83, 0xed, 0x4b, 0xb9, 0x67, 0x78, 0x1a, 0xd5, 0x6c,
     0x3c, 0x7d, 0xa3, 0xd3, 0xf2, 0x07, 0x7d, 0xfb, 0xc8, 0x3a};



/* Bitfields of FIs stored in the lists above to indicate if it was used or not */
/* The attributes from the FI sheet are appended at the end as u32 variables */
static const u32 spoc_ads_fi_values[] = { /* 16 bytes */
    0x12345678, /* Word 0: Magic number to identify endianness */
    0 | /* Word1 start */
#if (F_AD_ACC_CURVES == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_AD_ACC_PEDESTRIANS == F_DAS_ON)
    (1u << 1u) |
#endif
#if (F_AD_ACC_ROAD_NODES == F_DAS_ON)
    (1u << 2u) |
#endif
#if (F_AD_ACC_SPEED_LIMITS == F_DAS_ON)
    (1u << 3u) |
#endif
#if (F_AD_ACC_UNDERTAKE_PREV == F_DAS_ON)
    (1u << 4u) |
#endif
#if (F_AD_AEB_INPUT == F_DAS_ON)
    (1u << 5u) |
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    (1u << 6u) |
#endif
#if (F_AD_CROSSING_TARGETS == F_DAS_ON)
    (1u << 7u) |
#endif
#if (F_AD_DRSM_FUNCTION == F_DAS_ON)
    (1u << 8u) |
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    (1u << 9u) |
#endif
#if (F_AD_EXT_ALCD == F_DAS_ON)
    (1u << 10u) |
#endif
#if (F_AD_EXT_DMS == F_DAS_ON)
    (1u << 11u) |
#endif
#if (F_AD_EXT_TRAFFIC_RULES == F_DAS_ON)
    (1u << 12u) |
#endif
#if (F_AD_EXT_TRAFFIC_SIGNS == F_DAS_ON)
    (1u << 13u) |
#endif
#if (F_AD_FUSA_LATERAL == F_DAS_ON)
    (1u << 14u) |
#endif
#if (F_AD_FUSA_LONG == F_DAS_ON)
    (1u << 15u) |
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
    (1u << 16u) |
#endif
#if (F_AD_HOD_NN_ALGO == F_DAS_ON)
    (1u << 17u) |
#endif
#if (F_AD_INTERNAL_HMI == F_DAS_ON)
    (1u << 18u) |
#endif
#if (F_AD_INT_ALCD == F_DAS_ON)
    (1u << 19u) |
#endif
#if (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
    (1u << 20u) |
#endif
#if (F_AD_LANE_BACKTRACKING == F_DAS_ON)
    (1u << 21u) |
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    (1u << 22u) |
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    (1u << 23u) |
#endif
#if (F_AD_LONG_CONTROL == F_DAS_ON)
    (1u << 24u) |
#endif
#if (F_AD_LONG_TARGETS == F_DAS_ON)
    (1u << 25u) |
#endif
#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
    (1u << 26u) |
#endif
#if (F_AD_MAP_FUSION == F_DAS_ON)
    (1u << 27u) |
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
    (1u << 28u) |
#endif
#if (F_AD_ROUTE_PLANNING == F_DAS_ON)
    (1u << 29u) |
#endif
#if (F_AD_SHIFT_IN_LANE == F_DAS_ON)
    (1u << 30u) |
#endif
#if (F_AD_SLCA_FUNCTION == F_DAS_ON)
    (1u << 31u) |
#endif
    0,

    0 | /* Word2 start */
#if (F_AD_VEH_FOLLOW == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    (1u << 1u) |
#endif
    0,
#ifdef A_AD_EMOD_MAX_NUM_OBJECTS
    A_AD_EMOD_MAX_NUM_OBJECTS /* Word3 */
#else
    0 /* Word3 */
#endif
};

#ifdef __cplusplus
}
#endif

#endif /* I_SPOC_ADS_FI_H */
