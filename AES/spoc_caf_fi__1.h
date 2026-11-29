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

#ifndef I_SPOC_CAF_FI_H
#define I_SPOC_CAF_FI_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif
/******************************************************************************/
/*  Note: This file shall be included only after inclusion of tmp_pdf.h       */
/******************************************************************************/


/* ********** Start: List of FIs ********** 
    F_DAS_BRAKING_STATIC_1
    F_DAS_CAFS_AEB_1
    F_DAS_CAFS_BSIS_MOIS_1
    F_DAS_CAFS_CV_AEB_1
    F_DAS_CAFS_DGAF_AEB_1
    F_DAS_CAFS_DOWS_1
    F_DAS_CAFS_FCTA_1
    F_DAS_CAFS_LCAS_1
    F_DAS_CAFS_MOIS_1
    F_DAS_CAFS_PLATFORM_1
    F_DAS_CAFS_RCTA_1
    F_DAS_CAFS_RCWA_1
    A_DAS_CAFS_RUTM_1
   **********   End: List of FIs ********** */

/* FIs as a list stored in the compressed form */
static const u8 spoc_caf_compressed_fi[] = { /* 99 bytes (uncompressed 252 bytes) */
     0x78, 0x9c, 0x6d, 0xcd, 0x31, 0x12, 0x80, 0x20, 0x0c, 0x04, 0xc0, 0x0f, 0xd9, 0xf8, 0x84, 0x23,
     0x1a, 0x86, 0x11, 0xc5, 0x21, 0x51, 0xca, 0xfc, 0xff, 0x17, 0xa2, 0x95, 0x88, 0x4d, 0x8a, 0x9d,
     0xbb, 0x0b, 0xdb, 0x04, 0x31, 0x97, 0xb1, 0x84, 0xcd, 0x9b, 0x28, 0x34, 0x90, 0x8d, 0x03, 0x3f,
     0x4c, 0x60, 0x31, 0xcc, 0xae, 0x05, 0x27, 0x41, 0x6c, 0x4d, 0xf5, 0x34, 0x4c, 0x67, 0x1f, 0x9d,
     0x3c, 0xf8, 0x47, 0x53, 0xf9, 0x74, 0x99, 0x14, 0xad, 0x44, 0xc2, 0x27, 0xd3, 0x7f, 0xdc, 0x23,
     0x94, 0x53, 0x5e, 0x5b, 0xcd, 0xdd, 0x56, 0xa6, 0x72, 0x0b, 0x5e, 0x72, 0x68, 0x6d, 0x5d, 0x6c,
     0xf6, 0x49, 0xc0};



/* Bitfields of FIs stored in the lists above to indicate if it was used or not */
/* The attributes from the FI sheet are appended at the end as u32 variables */
static const u32 spoc_caf_fi_values[] = { /* 12 bytes */
    0x12345678, /* Word 0: Magic number to identify endianness */
    0 | /* Word1 start */
#if (F_DAS_BRAKING_STATIC_1 == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_DAS_CAFS_AEB_1 == F_DAS_ON)
    (1u << 1u) |
#endif
#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    (1u << 2u) |
#endif
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    (1u << 3u) |
#endif
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    (1u << 4u) |
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    (1u << 5u) |
#endif
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
    (1u << 6u) |
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    (1u << 7u) |
#endif
#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    (1u << 8u) |
#endif
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    (1u << 9u) |
#endif
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
    (1u << 10u) |
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    (1u << 11u) |
#endif
    0,
#ifdef A_DAS_CAFS_RUTM_1
    A_DAS_CAFS_RUTM_1 /* Word2 */
#else
    0 /* Word2 */
#endif
};

#ifdef __cplusplus
}
#endif

#endif /* I_SPOC_CAF_FI_H */
