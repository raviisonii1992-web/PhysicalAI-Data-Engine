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

#ifndef I_SPOC_OBJ_FI_H
#define I_SPOC_OBJ_FI_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif
/******************************************************************************/
/*  Note: This file shall be included only after inclusion of tmp_pdf.h       */
/******************************************************************************/


/* ********** Start: List of FIs ********** 
    F_DAS_DASTE_SVS_HANDLER_1
    F_DAS_EXTERNAL_BOUNDARY_1
    F_DAS_EXTERNAL_OBJ_TRACKER_1
    F_DAS_EXTERNAL_PD_TRACKER_1
    F_DAS_HD_MAP_1
    F_DAS_KOOL_1
    F_DAS_MAP_2ND_CORE_1
    F_DAS_MAP_ARB_EXTERNAL_OBJECTS_1
    F_DAS_MAP_BOFU_FRONT_CAM_2
    F_DAS_MAP_BOFU_RADAR_2
    F_DAS_MAP_BOUNDARY_FUSION_1
    F_DAS_MAP_BOUNDARY_FUSION_2
    F_DAS_MAP_CV3_DYN_INPUT_1
    F_DAS_MAP_CV3_PSMD_INP_1
    F_DAS_MAP_DRV_SIDE_CV_INPUT_1
    F_DAS_MAP_DYN_CAM_PD_1
    F_DAS_MAP_DYN_CV_BOX_1
    F_DAS_MAP_DYN_FRONT_CAM_1
    F_DAS_MAP_DYN_LIDAR_1
    F_DAS_MAP_DYN_OBJ_FRONT_CAM_1
    F_DAS_MAP_DYN_OBJ_LIDAR_1
    F_DAS_MAP_DYN_OBJ_RADAR_1
    F_DAS_MAP_DYN_OBJ_SVC_BOX_1
    F_DAS_MAP_DYN_OBJ_ULS_1
    F_DAS_MAP_DYN_RADAR_1
    F_DAS_MAP_DYN_ULS_1
    F_DAS_MAP_EXTD_TARGET_TRACKER_1
    F_DAS_MAP_FREESPACE_GRID_1
    F_DAS_MAP_FSG_1BIT_1
    F_DAS_MAP_FSG_CV3_5_HEIGHT_MAP_1
    F_DAS_MAP_FSG_CV3_5_SEM_MAP_1
    F_DAS_MAP_FSG_LIDAR_1
    F_DAS_MAP_FSG_NFORM_2
    F_DAS_MAP_FSG_RADAR_1
    F_DAS_MAP_FSG_ULS_1
    F_DAS_MAP_HOST_MOV_EST_1
    F_DAS_MAP_INT_OBJ_PD_DISABLE_1
    F_DAS_MAP_INT_OBJ_TRACKER_1
    F_DAS_MAP_INT_PD_TRACKER_1
    F_DAS_MAP_LANE_TCKR_RCV_1
    F_DAS_MAP_LANE_TCKR_SIDE_CV_1
    F_DAS_MAP_LIDAR_INPUT_FEAT_1
    F_DAS_MAP_LINEMARKS_1
    F_DAS_MAP_LOC_CAMERA_1
    F_DAS_MAP_LOC_CAMERA_2
    F_DAS_MAP_LOC_FEATURE_1
    F_DAS_MAP_LOC_FUSION_1
    F_DAS_MAP_LOC_HDL_1
    F_DAS_MAP_LOC_LINE_1
    F_DAS_MAP_LOC_MAKECENTRAL_1
    F_DAS_MAP_LOC_POINT_1
    F_DAS_MAP_LOC_POINT_MATCHER_1
    F_DAS_MAP_LOC_SEMANTIC_1
    F_DAS_MAP_LOC_SLAM_1
    F_DAS_MAP_LOC_SLAM_6D_1
    F_DAS_MAP_MAXIEYE_FCAM_UDP_RAW_1
    F_DAS_MAP_MEOW_1
    F_DAS_MAP_ME_FCAM_SPI_RAW_1
    F_DAS_MAP_NFORM_STATIC_INPUT_1
    F_DAS_MAP_NFORM_STATIC_INPUT_2
    F_DAS_MAP_OBJ_TCKR_RCV_1
    F_DAS_MAP_OBJ_TCKR_SIDE_CV_1
    F_DAS_MAP_ODOM_PARTICLES_1
    F_DAS_MAP_PD_TCKR_RCV_1
    F_DAS_MAP_PD_TCKR_SIDE_CV_1
    F_DAS_MAP_PD_TRACKER_1
    F_DAS_MAP_PLATFORM_1
    F_DAS_MAP_RADAR_CAN_FD_INPUT_1
    F_DAS_MAP_RCV_INPUT_1
    F_DAS_MAP_STA_CNN_CURBS_1
    F_DAS_MAP_STA_CNN_SLOTS_1
    F_DAS_MAP_STA_DEPTH_1
    F_DAS_MAP_STA_ENABLE_CLUSTERS_1
    F_DAS_MAP_STA_FUSION_1
    F_DAS_MAP_STA_LIDAR_FEAT_1
    F_DAS_MAP_STA_NFORM_1
    F_DAS_MAP_STA_NFORM_2
    F_DAS_MAP_STA_OBJ_FUSION_1
    F_DAS_MAP_STA_RADAR_FEAT_1
    F_DAS_MAP_STA_ULS_1
    F_DAS_MAP_SVC_BEZ_LINE_3_5
    F_DAS_MAP_SVC_BOX_3_5
    F_DAS_MAP_SVC_GND_FEATURES_3_5
    F_DAS_MAP_SVC_GND_MARKING_3_5
    F_DAS_MAP_SVC_HEIGHT_GRID_3_5
    F_DAS_MAP_SVC_LINES_3_5
    F_DAS_MAP_SVC_SEM_GRID_3_5
    F_DAS_MAP_SVC_TRAFFIC_SIGNS_3_5
    F_DAS_MAP_TABF_EXTERNAL_OBJECTS_1
    F_DAS_MAP_ULS_INPUT_1
    F_DAS_MAP_VW_KSS_OBJECT_SHIFT
    F_DAS_RADAR_LANE_CHANGE_CHECK_1
    F_DAS_RX_VALEO_RAD_OVER_CAN_1
    F_DAS_RX_VALEO_RAD_OVER_ETH_1
    F_DAS_VALEO_DGPS_1
    A_DAS_DSTD_CV3_5_WEAKNESS_BOBBYCAR_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CONE_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CURB_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CYCLIST_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_PED_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_PILLAR_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_FREE
    A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_OCCUPIED
    A_DAS_DSTD_CV3_5_WEAKNESS_VEHICLE_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_WHEELSTOPPER_EXIST_PROB_THR
    A_DAS_MAP_MAX_NUM_RADARS
    A_DAS_MAP_MAX_NUM_RADARS_PER_TYPE
    A_DAS_MAP_MAX_ODOM_PARTICLES
    A_DAS_MAP_MEFC_VERSION
    A_DAS_MAP_RADAR_MXR_11_SUPPORT
    A_DAS_MAX_NUM_CNN_SLOTS
    A_DAS_MAX_NUM_EXTENDED_OBJECTS
    A_DAS_MAX_NUM_EXTERNAL_EXTENDED_OBJECTS
    A_DAS_MAX_NUM_EXTERNAL_PEDESTRIANS
    A_DAS_MAX_NUM_PEDESTRIANS
    A_DAS_MAX_NUM_SENSORS_LIDAR
    A_DAS_MAX_NUM_STATIC_POINTS
    A_DAS_OBJD_RUTM_1
    A_DAS_RADAR_ZPY_TYPE
    A_DAS_RCIH_LOCK_ENABLE
    A_DAS_STATIC_MAP_SIZE_M
   **********   End: List of FIs ********** */

/* FIs as a list stored in the compressed form */
static const u8 spoc_obj_compressed_fi[] = { /* 846 bytes (uncompressed 3383 bytes) */
     0x78, 0x9c, 0x9d, 0x56, 0xcb, 0x92, 0xdb, 0x20, 0x10, 0xfc, 0xa1, 0x5c, 0xd6, 0xa9, 0xe4, 0x8e,
     0x60, 0x24, 0x11, 0x21, 0xa0, 0x00, 0xc9, 0xf6, 0x5e, 0xf8, 0xff, 0xbf, 0xc8, 0x0c, 0xc8, 0x5e,
     0xf3, 0xd0, 0x96, 0x93, 0xc3, 0xd6, 0x96, 0xbb, 0x67, 0xd0, 0x30, 0xf4, 0x34, 0x8c, 0x51, 0x30,
     0x4f, 0x7f, 0x01, 0xa2, 0xdf, 0x7d, 0x9c, 0x99, 0x16, 0x0a, 0x5c, 0xfc, 0xf8, 0x31, 0x26, 0x06,
     0x6e, 0x01, 0x9c, 0x66, 0x2a, 0x0e, 0x66, 0xd3, 0x82, 0xb9, 0x7b, 0xcb, 0x98, 0xe1, 0x4f, 0x0c,
     0x8e, 0xf1, 0xa5, 0x97, 0x66, 0x45, 0xc3, 0xcd, 0x22, 0xae, 0xcc, 0x3e, 0x7f, 0x2e, 0xc6, 0xa8,
     0xe7, 0x0f, 0x22, 0x2e, 0x5a, 0x44, 0x6e, 0x1c, 0x14, 0x20, 0x73, 0x43, 0xf1, 0x45, 0xe0, 0xc1,
     0x17, 0x01, 0x83, 0x19, 0xb7, 0x38, 0x3a, 0xa3, 0x43, 0xe4, 0x6c, 0x8d, 0x97, 0x9a, 0x72, 0x0c,
     0xab, 0xaf, 0xe0, 0x63, 0x47, 0xe3, 0xe6, 0xa5, 0xd1, 0xd5, 0x6a, 0x25, 0xf7, 0x9a, 0xc7, 0xf7,
     0x9f, 0x51, 0xdc, 0x75, 0x94, 0xda, 0x6e, 0xa1, 0xc8, 0x22, 0xc6, 0xfa, 0x55, 0x10, 0x55, 0x10,
     0xc2, 0xed, 0xd1, 0x4b, 0x01, 0x18, 0xd1, 0x49, 0xa3, 0xc5, 0xa8, 0x66, 0xec, 0x55, 0x03, 0xef,
     0x58, 0xca, 0xad, 0x81, 0xbf, 0xf6, 0x59, 0x33, 0x4a, 0xd2, 0x36, 0x6b, 0x94, 0x8e, 0xe8, 0x3c,
     0x87, 0xd8, 0xf3, 0xbc, 0xdc, 0xb8, 0x1e, 0xe3, 0x77, 0xde, 0xad, 0x8e, 0xb8, 0x4d, 0xf9, 0x06,
     0xef, 0xaf, 0x54, 0x47, 0xe2, 0x29, 0xa3, 0x66, 0x98, 0x9b, 0x20, 0x34, 0xd2, 0x21, 0x7e, 0x74,
     0x00, 0xde, 0x32, 0x0e, 0x71, 0x72, 0xb2, 0xec, 0xd8, 0xe8, 0xa7, 0xf8, 0x31, 0xc8, 0xd0, 0x80,
     0x74, 0x30, 0xbf, 0xe2, 0x0c, 0x72, 0x9a, 0x43, 0x21, 0xbe, 0x32, 0xc0, 0xc3, 0xda, 0x65, 0xdb,
     0xe6, 0x10, 0xaa, 0x47, 0xe3, 0x4a, 0xa1, 0x11, 0xda, 0x6e, 0x92, 0xd0, 0x7a, 0x93, 0xb3, 0xf1,
     0x58, 0x88, 0xd9, 0x23, 0xf8, 0xb2, 0x5a, 0x89, 0x67, 0x44, 0xfd, 0x43, 0x2d, 0x08, 0xe9, 0xd9,
     0xa0, 0xa0, 0x4b, 0xf7, 0x1a, 0x43, 0x5c, 0x67, 0xdc, 0x88, 0x52, 0x4c, 0x43, 0x0c, 0x7c, 0x71,
     0xd1, 0xa1, 0xa2, 0xfa, 0xcc, 0x43, 0x9f, 0x05, 0x9b, 0x36, 0x9e, 0x15, 0x3b, 0x02, 0x0b, 0x15,
     0xa9, 0x61, 0x65, 0x6e, 0x29, 0x77, 0xa6, 0x0c, 0x27, 0x91, 0x81, 0x63, 0x67, 0xf0, 0xa5, 0x82,
     0x69, 0xe1, 0xad, 0x1a, 0xf7, 0x84, 0xb7, 0x63, 0x49, 0xf0, 0x2c, 0x54, 0x83, 0x51, 0x29, 0x0d,
     0xb8, 0xb2, 0x05, 0x38, 0x68, 0xec, 0x47, 0x9b, 0x60, 0x0d, 0x75, 0xab, 0x8f, 0xae, 0x2c, 0xf0,
     0xb9, 0x6e, 0x20, 0xb2, 0xa8, 0x0e, 0xa6, 0x83, 0xe4, 0x2d, 0xa1, 0xaa, 0xa1, 0x7a, 0x82, 0xbf,
     0x4b, 0x7d, 0xae, 0xec, 0x26, 0xe1, 0x0e, 0x71, 0xa4, 0x29, 0xdc, 0x84, 0x45, 0xb1, 0x5c, 0xcb,
     0x00, 0x30, 0x35, 0x90, 0x83, 0xbd, 0x95, 0x4d, 0x70, 0xd6, 0x9f, 0x0f, 0x8c, 0x6a, 0x6a, 0x5d,
     0xa5, 0x43, 0xbf, 0x76, 0x3e, 0xa9, 0xa8, 0xa7, 0x88, 0x27, 0xd1, 0x13, 0x84, 0x11, 0x06, 0x7d,
     0x8a, 0x39, 0x5c, 0x53, 0x41, 0x79, 0xf0, 0x24, 0xbd, 0xde, 0x7a, 0x0f, 0xbc, 0xb7, 0xdc, 0x89,
     0x5c, 0xad, 0x62, 0x21, 0x55, 0xff, 0x0a, 0xe6, 0xc1, 0xe2, 0x0c, 0xdd, 0x4f, 0x74, 0xb6, 0xeb,
     0xba, 0xd6, 0x8a, 0xdb, 0x8f, 0x5c, 0xa3, 0x8f, 0x6e, 0x6e, 0xf0, 0x5d, 0xc6, 0x2b, 0x13, 0x5a,
     0x46, 0x80, 0x0d, 0x73, 0x83, 0x82, 0x4e, 0x03, 0xc9, 0xd5, 0x86, 0xd7, 0xa5, 0x6b, 0xb3, 0x3a,
     0x8a, 0x25, 0x38, 0x4f, 0x51, 0x33, 0x3f, 0x44, 0xe9, 0x66, 0x9b, 0x5f, 0xe8, 0xa5, 0x42, 0x93,
     0x89, 0xf7, 0xbf, 0x90, 0x7b, 0xd3, 0xfd, 0x42, 0xed, 0x3c, 0xc9, 0xb4, 0xe1, 0x33, 0x8f, 0x0c,
     0x9a, 0x5e, 0x4d, 0xa1, 0x9f, 0xb7, 0xe8, 0x84, 0x57, 0xf2, 0x31, 0xa6, 0xfe, 0x84, 0x26, 0x27,
     0x90, 0x7a, 0xea, 0xb0, 0x87, 0xed, 0x26, 0xb7, 0x6e, 0x59, 0xaa, 0xa3, 0xb7, 0x26, 0x79, 0xf1,
     0x49, 0x0a, 0x4a, 0x66, 0x1c, 0x51, 0xd4, 0x5e, 0x4e, 0xba, 0x4e, 0x0d, 0x6c, 0x18, 0xbf, 0x7f,
     0x28, 0x50, 0x43, 0x5a, 0xa1, 0xec, 0xd7, 0xb8, 0x78, 0x7f, 0x24, 0x44, 0x3f, 0xcb, 0x31, 0x1c,
     0x6c, 0xee, 0x6d, 0xf2, 0x49, 0x8e, 0xaf, 0xa3, 0x89, 0xfe, 0x01, 0x5f, 0x9e, 0xd9, 0xee, 0x16,
     0x77, 0xa6, 0xc0, 0x50, 0x60, 0x34, 0x3b, 0x64, 0x8d, 0x9e, 0xb3, 0xf0, 0x22, 0xac, 0x4c, 0x89,
     0xc9, 0x52, 0x89, 0x2c, 0x3f, 0xc5, 0x3c, 0x5e, 0x7f, 0xf9, 0x3a, 0xba, 0x02, 0x5b, 0xb0, 0x39,
     0x1e, 0x0f, 0x65, 0x18, 0xee, 0x1c, 0xab, 0x80, 0x9b, 0xc4, 0xfb, 0xc2, 0x3a, 0x33, 0xc4, 0x30,
     0xbb, 0x6f, 0x32, 0xb8, 0xc1, 0x72, 0xdf, 0x8f, 0xde, 0xd2, 0xeb, 0xea, 0xdd, 0xe8, 0x3b, 0x57,
     0x14, 0xfa, 0x76, 0x82, 0x05, 0xf1, 0x0f, 0xc1, 0x52, 0xa9, 0x7f, 0xd9, 0x29, 0xcd, 0x6f, 0x8e,
     0x06, 0x8d, 0x6f, 0x82, 0x47, 0x46, 0x7a, 0x26, 0xfc, 0x47, 0x9a, 0xe1, 0x7c, 0xb3, 0x12, 0xc4,
     0x37, 0xa9, 0x3b, 0xcc, 0xe4, 0x7e, 0xef, 0x97, 0x78, 0x9d, 0x01, 0x94, 0x0f, 0xc6, 0x5a, 0x38,
     0xd9, 0xd8, 0x71, 0x39, 0x44, 0xbd, 0xad, 0x59, 0x6f, 0xfe, 0x94, 0x88, 0xb4, 0x48, 0xb8, 0x5b,
     0xa8, 0x22, 0x4a, 0x67, 0x7e, 0x25, 0x61, 0xe4, 0x58, 0xb3, 0x23, 0xe3, 0x78, 0x81, 0xb3, 0xac,
     0xd7, 0x1b, 0x3a, 0xef, 0x47, 0xf4, 0x9b, 0xb5, 0xc6, 0x85, 0x27, 0x9d, 0x3f, 0xf8, 0xb4, 0xc7,
     0x0a, 0xa7, 0xf1, 0xd2, 0x02, 0x0f, 0xf5, 0x18, 0xaf, 0x0e, 0x9d, 0xa6, 0xef, 0xdd, 0x38, 0xd4,
     0x07, 0x3e, 0x83, 0x9c, 0x64, 0xba, 0x0e, 0x39, 0x67, 0x3c, 0x68, 0x6f, 0xb0, 0x1b, 0xc9, 0x5b,
     0x6b, 0x2e, 0xdf, 0x79, 0xe9, 0x36, 0x7f, 0xe4, 0x61, 0x09, 0x22, 0xba, 0x2d, 0xac, 0xcf, 0x41,
     0xcb, 0x0d, 0xf8, 0xb4, 0xf7, 0xd7, 0x6e, 0x3a, 0x2e, 0x67, 0xba, 0xbe, 0x97, 0xc3, 0xeb, 0x0f,
     0xf8, 0x58, 0x31, 0x19, 0x90, 0xfc, 0x84, 0xb8, 0xfe, 0x05, 0xa6, 0xcd, 0xf9, 0x40};



/* Bitfields of FIs stored in the lists above to indicate if it was used or not */
/* The attributes from the FI sheet are appended at the end as u32 variables */
static const u32 spoc_obj_fi_values[] = { /* 120 bytes */
    0x12345678, /* Word 0: Magic number to identify endianness */
    0 | /* Word1 start */
#if (F_DAS_DASTE_SVS_HANDLER_1 == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_DAS_EXTERNAL_BOUNDARY_1 == F_DAS_ON)
    (1u << 1u) |
#endif
#if (F_DAS_EXTERNAL_OBJ_TRACKER_1 == F_DAS_ON)
    (1u << 2u) |
#endif
#if (F_DAS_EXTERNAL_PD_TRACKER_1 == F_DAS_ON)
    (1u << 3u) |
#endif
#if (F_DAS_HD_MAP_1 == F_DAS_ON)
    (1u << 4u) |
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
    (1u << 5u) |
#endif
#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
    (1u << 6u) |
#endif
#if (F_DAS_MAP_ARB_EXTERNAL_OBJECTS_1 == F_DAS_ON)
    (1u << 7u) |
#endif
#if (F_DAS_MAP_BOFU_FRONT_CAM_2 == F_DAS_ON)
    (1u << 8u) |
#endif
#if (F_DAS_MAP_BOFU_RADAR_2 == F_DAS_ON)
    (1u << 9u) |
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_1 == F_DAS_ON)
    (1u << 10u) |
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_2 == F_DAS_ON)
    (1u << 11u) |
#endif
#if (F_DAS_MAP_CV3_DYN_INPUT_1 == F_DAS_ON)
    (1u << 12u) |
#endif
#if (F_DAS_MAP_CV3_PSMD_INP_1 == F_DAS_ON)
    (1u << 13u) |
#endif
#if (F_DAS_MAP_DRV_SIDE_CV_INPUT_1 == F_DAS_ON)
    (1u << 14u) |
#endif
#if (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON)
    (1u << 15u) |
#endif
#if (F_DAS_MAP_DYN_CV_BOX_1 == F_DAS_ON)
    (1u << 16u) |
#endif
#if (F_DAS_MAP_DYN_FRONT_CAM_1 == F_DAS_ON)
    (1u << 17u) |
#endif
#if (F_DAS_MAP_DYN_LIDAR_1 == F_DAS_ON)
    (1u << 18u) |
#endif
#if (F_DAS_MAP_DYN_OBJ_FRONT_CAM_1 == F_DAS_ON)
    (1u << 19u) |
#endif
#if (F_DAS_MAP_DYN_OBJ_LIDAR_1 == F_DAS_ON)
    (1u << 20u) |
#endif
#if (F_DAS_MAP_DYN_OBJ_RADAR_1 == F_DAS_ON)
    (1u << 21u) |
#endif
#if (F_DAS_MAP_DYN_OBJ_SVC_BOX_1 == F_DAS_ON)
    (1u << 22u) |
#endif
#if (F_DAS_MAP_DYN_OBJ_ULS_1 == F_DAS_ON)
    (1u << 23u) |
#endif
#if (F_DAS_MAP_DYN_RADAR_1 == F_DAS_ON)
    (1u << 24u) |
#endif
#if (F_DAS_MAP_DYN_ULS_1 == F_DAS_ON)
    (1u << 25u) |
#endif
#if (F_DAS_MAP_EXTD_TARGET_TRACKER_1 == F_DAS_ON)
    (1u << 26u) |
#endif
#if (F_DAS_MAP_FREESPACE_GRID_1 == F_DAS_ON)
    (1u << 27u) |
#endif
#if (F_DAS_MAP_FSG_1BIT_1 == F_DAS_ON)
    (1u << 28u) |
#endif
#if (F_DAS_MAP_FSG_CV3_5_HEIGHT_MAP_1 == F_DAS_ON)
    (1u << 29u) |
#endif
#if (F_DAS_MAP_FSG_CV3_5_SEM_MAP_1 == F_DAS_ON)
    (1u << 30u) |
#endif
#if (F_DAS_MAP_FSG_LIDAR_1 == F_DAS_ON)
    (1u << 31u) |
#endif
    0,

    0 | /* Word2 start */
#if (F_DAS_MAP_FSG_NFORM_2 == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_DAS_MAP_FSG_RADAR_1 == F_DAS_ON)
    (1u << 1u) |
#endif
#if (F_DAS_MAP_FSG_ULS_1 == F_DAS_ON)
    (1u << 2u) |
#endif
#if (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON)
    (1u << 3u) |
#endif
#if (F_DAS_MAP_INT_OBJ_PD_DISABLE_1 == F_DAS_ON)
    (1u << 4u) |
#endif
#if (F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON)
    (1u << 5u) |
#endif
#if (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON)
    (1u << 6u) |
#endif
#if (F_DAS_MAP_LANE_TCKR_RCV_1 == F_DAS_ON)
    (1u << 7u) |
#endif
#if (F_DAS_MAP_LANE_TCKR_SIDE_CV_1 == F_DAS_ON)
    (1u << 8u) |
#endif
#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
    (1u << 9u) |
#endif
#if (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
    (1u << 10u) |
#endif
#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
    (1u << 11u) |
#endif
#if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
    (1u << 12u) |
#endif
#if (F_DAS_MAP_LOC_FEATURE_1 == F_DAS_ON)
    (1u << 13u) |
#endif
#if (F_DAS_MAP_LOC_FUSION_1 == F_DAS_ON)
    (1u << 14u) |
#endif
#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
    (1u << 15u) |
#endif
#if (F_DAS_MAP_LOC_LINE_1 == F_DAS_ON)
    (1u << 16u) |
#endif
#if (F_DAS_MAP_LOC_MAKECENTRAL_1 == F_DAS_ON)
    (1u << 17u) |
#endif
#if (F_DAS_MAP_LOC_POINT_1 == F_DAS_ON)
    (1u << 18u) |
#endif
#if (F_DAS_MAP_LOC_POINT_MATCHER_1 == F_DAS_ON)
    (1u << 19u) |
#endif
#if (F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
    (1u << 20u) |
#endif
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
    (1u << 21u) |
#endif
#if (F_DAS_MAP_LOC_SLAM_6D_1 == F_DAS_ON)
    (1u << 22u) |
#endif
#if (F_DAS_MAP_MAXIEYE_FCAM_UDP_RAW_1 == F_DAS_ON)
    (1u << 23u) |
#endif
#if (F_DAS_MAP_MEOW_1 == F_DAS_ON)
    (1u << 24u) |
#endif
#if (F_DAS_MAP_ME_FCAM_SPI_RAW_1 == F_DAS_ON)
    (1u << 25u) |
#endif
#if (F_DAS_MAP_NFORM_STATIC_INPUT_1 == F_DAS_ON)
    (1u << 26u) |
#endif
#if (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON)
    (1u << 27u) |
#endif
#if (F_DAS_MAP_OBJ_TCKR_RCV_1 == F_DAS_ON)
    (1u << 28u) |
#endif
#if (F_DAS_MAP_OBJ_TCKR_SIDE_CV_1 == F_DAS_ON)
    (1u << 29u) |
#endif
#if (F_DAS_MAP_ODOM_PARTICLES_1 == F_DAS_ON)
    (1u << 30u) |
#endif
#if (F_DAS_MAP_PD_TCKR_RCV_1 == F_DAS_ON)
    (1u << 31u) |
#endif
    0,

    0 | /* Word3 start */
#if (F_DAS_MAP_PD_TCKR_SIDE_CV_1 == F_DAS_ON)
    (1u << 0u) |
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    (1u << 1u) |
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    (1u << 2u) |
#endif
#if (F_DAS_MAP_RADAR_CAN_FD_INPUT_1 == F_DAS_ON)
    (1u << 3u) |
#endif
#if (F_DAS_MAP_RCV_INPUT_1 == F_DAS_ON)
    (1u << 4u) |
#endif
#if (F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON)
    (1u << 5u) |
#endif
#if (F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON)
    (1u << 6u) |
#endif
#if (F_DAS_MAP_STA_DEPTH_1 == F_DAS_ON)
    (1u << 7u) |
#endif
#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON)
    (1u << 8u) |
#endif
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    (1u << 9u) |
#endif
#if (F_DAS_MAP_STA_LIDAR_FEAT_1 == F_DAS_ON)
    (1u << 10u) |
#endif
#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    (1u << 11u) |
#endif
#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    (1u << 12u) |
#endif
#if (F_DAS_MAP_STA_OBJ_FUSION_1 == F_DAS_ON)
    (1u << 13u) |
#endif
#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)
    (1u << 14u) |
#endif
#if (F_DAS_MAP_STA_ULS_1 == F_DAS_ON)
    (1u << 15u) |
#endif
#if (F_DAS_MAP_SVC_BEZ_LINE_3_5 == F_DAS_ON)
    (1u << 16u) |
#endif
#if (F_DAS_MAP_SVC_BOX_3_5 == F_DAS_ON)
    (1u << 17u) |
#endif
#if (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON)
    (1u << 18u) |
#endif
#if (F_DAS_MAP_SVC_GND_MARKING_3_5 == F_DAS_ON)
    (1u << 19u) |
#endif
#if (F_DAS_MAP_SVC_HEIGHT_GRID_3_5 == F_DAS_ON)
    (1u << 20u) |
#endif
#if (F_DAS_MAP_SVC_LINES_3_5 == F_DAS_ON)
    (1u << 21u) |
#endif
#if (F_DAS_MAP_SVC_SEM_GRID_3_5 == F_DAS_ON)
    (1u << 22u) |
#endif
#if (F_DAS_MAP_SVC_TRAFFIC_SIGNS_3_5 == F_DAS_ON)
    (1u << 23u) |
#endif
#if (F_DAS_MAP_TABF_EXTERNAL_OBJECTS_1 == F_DAS_ON)
    (1u << 24u) |
#endif
#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    (1u << 25u) |
#endif
#if (F_DAS_MAP_VW_KSS_OBJECT_SHIFT == F_DAS_ON)
    (1u << 26u) |
#endif
#if (F_DAS_RADAR_LANE_CHANGE_CHECK_1 == F_DAS_ON)
    (1u << 27u) |
#endif
#if (F_DAS_RX_VALEO_RAD_OVER_CAN_1 == F_DAS_ON)
    (1u << 28u) |
#endif
#if (F_DAS_RX_VALEO_RAD_OVER_ETH_1 == F_DAS_ON)
    (1u << 29u) |
#endif
#if (F_DAS_VALEO_DGPS_1 == F_DAS_ON)
    (1u << 30u) |
#endif
    0,
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_BOBBYCAR_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_BOBBYCAR_EXIST_PROB_THR /* Word4 */,
#else
    0 /* Word4 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_CONE_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CONE_EXIST_PROB_THR /* Word5 */,
#else
    0 /* Word5 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_CURB_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CURB_EXIST_PROB_THR /* Word6 */,
#else
    0 /* Word6 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_CYCLIST_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_CYCLIST_EXIST_PROB_THR /* Word7 */,
#else
    0 /* Word7 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_PED_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_PED_EXIST_PROB_THR /* Word8 */,
#else
    0 /* Word8 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_PILLAR_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_PILLAR_EXIST_PROB_THR /* Word9 */,
#else
    0 /* Word9 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_FREE
    A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_FREE /* Word10 */,
#else
    0 /* Word10 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_OCCUPIED
    A_DAS_DSTD_CV3_5_WEAKNESS_SLOT_EXISTENCE_PROB_THR_OCCUPIED /* Word11 */,
#else
    0 /* Word11 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_VEHICLE_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_VEHICLE_EXIST_PROB_THR /* Word12 */,
#else
    0 /* Word12 */,
#endif
#ifdef A_DAS_DSTD_CV3_5_WEAKNESS_WHEELSTOPPER_EXIST_PROB_THR
    A_DAS_DSTD_CV3_5_WEAKNESS_WHEELSTOPPER_EXIST_PROB_THR /* Word13 */,
#else
    0 /* Word13 */,
#endif
#ifdef A_DAS_MAP_MAX_NUM_RADARS
    A_DAS_MAP_MAX_NUM_RADARS /* Word14 */,
#else
    0 /* Word14 */,
#endif
#ifdef A_DAS_MAP_MAX_NUM_RADARS_PER_TYPE
    A_DAS_MAP_MAX_NUM_RADARS_PER_TYPE /* Word15 */,
#else
    0 /* Word15 */,
#endif
#ifdef A_DAS_MAP_MAX_ODOM_PARTICLES
    A_DAS_MAP_MAX_ODOM_PARTICLES /* Word16 */,
#else
    0 /* Word16 */,
#endif
#ifdef A_DAS_MAP_MEFC_VERSION
    A_DAS_MAP_MEFC_VERSION /* Word17 */,
#else
    0 /* Word17 */,
#endif
#ifdef A_DAS_MAP_RADAR_MXR_11_SUPPORT
    A_DAS_MAP_RADAR_MXR_11_SUPPORT /* Word18 */,
#else
    0 /* Word18 */,
#endif
#ifdef A_DAS_MAX_NUM_CNN_SLOTS
    A_DAS_MAX_NUM_CNN_SLOTS /* Word19 */,
#else
    0 /* Word19 */,
#endif
#ifdef A_DAS_MAX_NUM_EXTENDED_OBJECTS
    A_DAS_MAX_NUM_EXTENDED_OBJECTS /* Word20 */,
#else
    0 /* Word20 */,
#endif
#ifdef A_DAS_MAX_NUM_EXTERNAL_EXTENDED_OBJECTS
    A_DAS_MAX_NUM_EXTERNAL_EXTENDED_OBJECTS /* Word21 */,
#else
    0 /* Word21 */,
#endif
#ifdef A_DAS_MAX_NUM_EXTERNAL_PEDESTRIANS
    A_DAS_MAX_NUM_EXTERNAL_PEDESTRIANS /* Word22 */,
#else
    0 /* Word22 */,
#endif
#ifdef A_DAS_MAX_NUM_PEDESTRIANS
    A_DAS_MAX_NUM_PEDESTRIANS /* Word23 */,
#else
    0 /* Word23 */,
#endif
#ifdef A_DAS_MAX_NUM_SENSORS_LIDAR
    A_DAS_MAX_NUM_SENSORS_LIDAR /* Word24 */,
#else
    0 /* Word24 */,
#endif
#ifdef A_DAS_MAX_NUM_STATIC_POINTS
    A_DAS_MAX_NUM_STATIC_POINTS /* Word25 */,
#else
    0 /* Word25 */,
#endif
#ifdef A_DAS_OBJD_RUTM_1
    A_DAS_OBJD_RUTM_1 /* Word26 */,
#else
    0 /* Word26 */,
#endif
#ifdef A_DAS_RADAR_ZPY_TYPE
    A_DAS_RADAR_ZPY_TYPE /* Word27 */,
#else
    0 /* Word27 */,
#endif
#ifdef A_DAS_RCIH_LOCK_ENABLE
    A_DAS_RCIH_LOCK_ENABLE /* Word28 */,
#else
    0 /* Word28 */,
#endif
#ifdef A_DAS_STATIC_MAP_SIZE_M
    A_DAS_STATIC_MAP_SIZE_M /* Word29 */
#else
    0 /* Word29 */
#endif
};

#ifdef __cplusplus
}
#endif

#endif /* I_SPOC_OBJ_FI_H */
