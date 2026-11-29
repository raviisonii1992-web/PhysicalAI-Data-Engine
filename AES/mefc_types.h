#ifndef I_MEFC_TYPES_H
#define I_MEFC_TYPES_H

#include "V1_EQ4/mefc_common_v13_v1_eq4.h"
#include "V2_EQ6L/mefc_common_v16_v2_eq6l.h"
#include "V3_EQ4/mefc_common_v17_v3_eq4.h"
#include "V3_EQ4/mefc_common_v16_v3_eq4.h"
#include "V4_EQ6L/mefc_common_v16_v4_eq6l.h"
#include "V6_EQ6L/mefc_common_v16_v6_eq6l.h"
#include "V5_EQ6L/mefc_common_v18_v5_eq6l.h"
#include "V1_EQ4/mefc_objects_v16_v1_eq4.h"
#include "V2_EQ6L/mefc_objects_v19_v2_eq6l.h"
#include "V3_EQ4/mefc_objects_v71_v3_eq4.h"
#include "V3_EQ4/mefc_objects_v70_v3_eq4.h"
#include "V3_EQ4/mefc_objects_v19_v3_eq4.h"
#include "V4_EQ6L/mefc_objects_v21_v4_eq6l.h"
#include "V6_EQ6L/mefc_objects_v21_v6_eq6l.h"
#include "V5_EQ6L/mefc_objects_v21_v5_eq6l.h"
#include "V1_EQ4/mefc_lanes_adjacent_v10_v1_eq4.h"
#include "V2_EQ6L/mefc_lanes_adjacent_v11_v2_eq6l.h"
#include "V3_EQ4/mefc_lanes_adjacent_v11_v3_eq4.h"
#include "V4_EQ6L/mefc_lanes_adjacent_v61_v4_eq6l.h"
#include "V4_EQ6L/mefc_lanes_adjacent_v11_v4_eq6l.h"
#include "V6_EQ6L/mefc_lanes_adjacent_v61_v6_eq6l.h"
#include "V5_EQ6L/mefc_lanes_adjacent_v11_v5_eq6l.h"
#include "V1_EQ4/mefc_lanes_host_v11_v1_eq4.h"
#include "V2_EQ6L/mefc_lanes_host_v13_v2_eq6l.h"
#include "V3_EQ4/mefc_lanes_host_v14_v3_eq4.h"
#include "V3_EQ4/mefc_lanes_host_v13_v3_eq4.h"
#include "V4_EQ6L/mefc_lanes_host_v63_v4_eq6l.h"
#include "V4_EQ6L/mefc_lanes_host_v13_v4_eq6l.h"
#include "V4_EQ6L/mefc_lanes_host_v14_v4_eq6l.h"
#include "V6_EQ6L/mefc_lanes_host_v63_v6_eq6l.h"
#include "V5_EQ6L/mefc_lanes_host_v14_v5_eq6l.h"
#include "V1_EQ4/mefc_lanes_road_edge_v13_v1_eq4.h"
#include "V2_EQ6L/mefc_lanes_road_edge_v15_v2_eq6l.h"
#include "V3_EQ4/mefc_lanes_road_edge_v15_v3_eq4.h"
#include "V4_EQ6L/mefc_lanes_road_edge_v65_v4_eq6l.h"
#include "V4_EQ6L/mefc_lanes_road_edge_v15_v4_eq6l.h"
#include "V6_EQ6L/mefc_lanes_road_edge_v65_v6_eq6l.h"
#include "V5_EQ6L/mefc_lanes_road_edge_v15_v5_eq6l.h"
#include "V1_EQ4/mefc_ds_traffic_signs_v6_v1_eq4.h"
#include "V2_EQ6L/mefc_ds_traffic_signs_v8_v2_eq6l.h"
#include "V3_EQ4/mefc_ds_traffic_signs_v10_v3_eq4.h"
#include "V4_EQ6L/mefc_ds_traffic_signs_v9_v4_eq6l.h"
#include "V4_EQ6L/mefc_ds_traffic_signs_v10_v4_eq6l.h"
#include "V6_EQ6L/mefc_ds_traffic_signs_v10_v6_eq6l.h"
#include "V5_EQ6L/mefc_ds_traffic_signs_v12_v5_eq6l.h"
#include "V1_EQ4/mefc_car_sensor_v15_v1_eq4.h"
#include "V2_EQ6L/mefc_car_sensor_v19_v2_eq6l.h"
#include "V3_EQ4/mefc_car_sensor_v20_v3_eq4.h"
#include "V3_EQ4/mefc_car_sensor_v19_v3_eq4.h"
#include "V4_EQ6L/mefc_car_sensor_v19_v4_eq6l.h"
#include "V6_EQ6L/mefc_car_sensor_v19_v6_eq6l.h"
#include "V5_EQ6L/mefc_car_sensor_v22_v5_eq6l.h"
#include "V1_EQ4/mefc_application_message_v22_v1_eq4.h"
#include "V3_EQ4/mefc_application_message_v27_v3_eq4.h"
#include "V3_EQ4/mefc_application_message_v26_v3_eq4.h"
#include "V1_EQ4/mefc_calibration_dynamic_v7_v1_eq4.h"
#include "V3_EQ4/mefc_calibration_dynamic_v7_v3_eq4.h"
#include "V1_EQ4/mefc_fcf_cv_dyn_v1_v1_eq4.h"
#include "V2_EQ6L/mefc_fcf_cv_dyn_v1_v2_eq6l.h"
#include "V3_EQ4/mefc_fcf_cv_dyn_v2_v3_eq4.h"
#include "V3_EQ4/mefc_fcf_cv_dyn_v1_v3_eq4.h"
#include "V4_EQ6L/mefc_fcf_cv_dyn_v1_v4_eq6l.h"
#include "V4_EQ6L/mefc_fcf_cv_dyn_v3_v4_eq6l.h"
#include "V6_EQ6L/mefc_fcf_cv_dyn_v4_v6_eq6l.h"
#include "V5_EQ6L/mefc_fcf_cv_dyn_v5_v5_eq6l.h"
#include "V1_EQ4/mefc_fcf_vd_dyn_v3_v1_eq4.h"
#include "V2_EQ6L/mefc_fcf_vd_dyn_v4_v2_eq6l.h"
#include "V3_EQ4/mefc_fcf_vd_dyn_v5_v3_eq4.h"
#include "V3_EQ4/mefc_fcf_vd_dyn_v4_v3_eq4.h"
#include "V4_EQ6L/mefc_fcf_vd_dyn_v4_v4_eq6l.h"
#include "V4_EQ6L/mefc_fcf_vd_dyn_v5_v4_eq6l.h"
#include "V6_EQ6L/mefc_fcf_vd_dyn_v6_v6_eq6l.h"
#include "V5_EQ6L/mefc_fcf_vd_dyn_v8_v5_eq6l.h"
#include "V1_EQ4/mefc_fcf_vru_dyn_v2_v1_eq4.h"
#include "V2_EQ6L/mefc_fcf_vru_dyn_v2_v2_eq6l.h"
#include "V3_EQ4/mefc_fcf_vru_dyn_v2_v3_eq4.h"
#include "V4_EQ6L/mefc_fcf_vru_dyn_v2_v4_eq6l.h"
#include "V4_EQ6L/mefc_fcf_vru_dyn_v3_v4_eq6l.h"
#include "V6_EQ6L/mefc_fcf_vru_dyn_v4_v6_eq6l.h"
#include "V5_EQ6L/mefc_fcf_vru_dyn_v5_v5_eq6l.h"
#include "V1_EQ4/mefc_environment_init_v8_v1_eq4.h"
#include "V2_EQ6L/mefc_environment_init_v9_v2_eq6l.h"
#include "V3_EQ4/mefc_environment_init_v11_v3_eq4.h"
#include "V3_EQ4/mefc_environment_init_v9_v3_eq4.h"
#include "V4_EQ6L/mefc_environment_init_v11_v4_eq6l.h"
#include "V4_EQ6L/mefc_environment_init_v10_v4_eq6l.h"
#include "V6_EQ6L/mefc_environment_init_v11_v6_eq6l.h"
#include "V5_EQ6L/mefc_environment_init_v11_v5_eq6l.h"
#include "V1_EQ4/mefc_calibration_spc_v4_v1_eq4.h"
#include "V3_EQ4/mefc_calibration_spc_v4_v3_eq4.h"
#include "V1_EQ4/mefc_calibration_static_v4_v1_eq4.h"
#include "V3_EQ4/mefc_calibration_static_v4_v3_eq4.h"
#include "V1_EQ4/mefc_fail_safe_v7_v1_eq4.h"
#include "V2_EQ6L/mefc_fail_safe_v9_v2_eq6l.h"
#include "V3_EQ4/mefc_fail_safe_v9_v3_eq4.h"
#include "V4_EQ6L/mefc_fail_safe_v9_v4_eq6l.h"
#include "V6_EQ6L/mefc_fail_safe_v9_v6_eq6l.h"
#include "V5_EQ6L/mefc_fail_safe_v9_v5_eq6l.h"
#include "V2_EQ6L/mefc_construction_area_v13_v2_eq6l.h"
#include "V4_EQ6L/mefc_construction_area_v13_v4_eq6l.h"
#include "V5_EQ6L/mefc_construction_area_v13_v5_eq6l.h"
#include "V2_EQ6L/mefc_lanes_applications_v14_v2_eq6l.h"
#include "V3_EQ4/mefc_lanes_applications_v14_v3_eq4.h"
#include "V4_EQ6L/mefc_lanes_applications_v64_v4_eq6l.h"
#include "V4_EQ6L/mefc_lanes_applications_v14_v4_eq6l.h"
#include "V6_EQ6L/mefc_lanes_applications_v64_v6_eq6l.h"
#include "V5_EQ6L/mefc_lanes_applications_v14_v5_eq6l.h"
#include "V2_EQ6L/mefc_application_message_eq5_v31_v2_eq6l.h"
#include "V4_EQ6L/mefc_application_message_eq5_v33_v4_eq6l.h"
#include "V4_EQ6L/mefc_application_message_eq5_v31_v4_eq6l.h"
#include "V4_EQ6L/mefc_application_message_eq5_v32_v4_eq6l.h"
#include "V6_EQ6L/mefc_application_message_eq5_v33_v6_eq6l.h"
#include "V5_EQ6L/mefc_application_message_eq5_v33_v5_eq6l.h"
#include "V2_EQ6L/mefc_calibration_output_v7_v2_eq6l.h"
#include "V4_EQ6L/mefc_calibration_output_v7_v4_eq6l.h"
#include "V6_EQ6L/mefc_calibration_output_v7_v6_eq6l.h"
#include "V5_EQ6L/mefc_calibration_output_v8_v5_eq6l.h"
#include "V2_EQ6L/mefc_calibration_to_save_v5_v2_eq6l.h"
#include "V4_EQ6L/mefc_calibration_to_save_v5_v4_eq6l.h"
#include "V6_EQ6L/mefc_calibration_to_save_v5_v6_eq6l.h"
#include "V5_EQ6L/mefc_calibration_to_save_v7_v5_eq6l.h"
#include "V5_EQ6L/mefc_objects_srd_v7_v5_eq6l.h"
#include "V5_EQ6L/mefc_fcf_aes_dyn_v3_v5_eq6l.h"

#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_SERL_HEADER_SIZE 5

enum MEFC_Common_E
{
    MEFC_COMMON_V_UNKNOWN = 0,
    MEFC_COMMON_V13_V1_EQ4,
    MEFC_COMMON_V16_V2_EQ6L,
    MEFC_COMMON_V17_V3_EQ4,
    MEFC_COMMON_V16_V3_EQ4,
    MEFC_COMMON_V16_V4_EQ6L,
    MEFC_COMMON_V16_V6_EQ6L,
    MEFC_COMMON_V18_V5_EQ6L
};

union MEFC_raw_Common_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Common_v13_V1_EQ4_S[MEFC_COMMON_V13_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Common_v16_V2_EQ6L_S[MEFC_COMMON_V16_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Common_v17_V3_EQ4_S[MEFC_COMMON_V17_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Common_v16_V3_EQ4_S[MEFC_COMMON_V16_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Common_v16_V4_EQ6L_S[MEFC_COMMON_V16_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Common_v16_V6_EQ6L_S[MEFC_COMMON_V16_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Common_v18_V5_EQ6L_S[MEFC_COMMON_V18_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_COMMON_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Common_U))

union MEFC_Common_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Common_v13_V1_EQ4_S common_v13_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Common_v16_V2_EQ6L_S common_v16_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Common_v17_V3_EQ4_S common_v17_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Common_v16_V3_EQ4_S common_v16_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Common_v16_V4_EQ6L_S common_v16_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Common_v16_V6_EQ6L_S common_v16_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Common_v18_V5_EQ6L_S common_v18_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Common_S
{
    union MEFC_Common_Data_U data;
    enum MEFC_Common_E version;
};

enum MEFC_Objects_E
{
    MEFC_OBJECTS_V_UNKNOWN = 0,
    MEFC_OBJECTS_V16_V1_EQ4,
    MEFC_OBJECTS_V19_V2_EQ6L,
    MEFC_OBJECTS_V71_V3_EQ4,
    MEFC_OBJECTS_V70_V3_EQ4,
    MEFC_OBJECTS_V19_V3_EQ4,
    MEFC_OBJECTS_V21_V4_EQ6L,
    MEFC_OBJECTS_V21_V6_EQ6L,
    MEFC_OBJECTS_V21_V5_EQ6L
};

union MEFC_raw_Objects_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Objects_v16_V1_EQ4_S[MEFC_OBJECTS_V16_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Objects_v19_V2_EQ6L_S[MEFC_OBJECTS_V19_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Objects_v71_V3_EQ4_S[MEFC_OBJECTS_V71_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Objects_v70_V3_EQ4_S[MEFC_OBJECTS_V70_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Objects_v19_V3_EQ4_S[MEFC_OBJECTS_V19_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Objects_v21_V4_EQ6L_S[MEFC_OBJECTS_V21_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Objects_v21_V6_EQ6L_S[MEFC_OBJECTS_V21_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Objects_v21_V5_EQ6L_S[MEFC_OBJECTS_V21_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_OBJECTS_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Objects_U))

union MEFC_Objects_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Objects_v16_V1_EQ4_S objects_v16_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Objects_v19_V2_EQ6L_S objects_v19_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Objects_v71_V3_EQ4_S objects_v71_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Objects_v70_V3_EQ4_S objects_v70_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Objects_v19_V3_EQ4_S objects_v19_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Objects_v21_V4_EQ6L_S objects_v21_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Objects_v21_V6_EQ6L_S objects_v21_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Objects_v21_V5_EQ6L_S objects_v21_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Objects_S
{
    union MEFC_Objects_Data_U data;
    enum MEFC_Objects_E version;
};

enum MEFC_Lanes_Adjacent_E
{
    MEFC_LANES_ADJACENT_V_UNKNOWN = 0,
    MEFC_LANES_ADJACENT_V10_V1_EQ4,
    MEFC_LANES_ADJACENT_V11_V2_EQ6L,
    MEFC_LANES_ADJACENT_V11_V3_EQ4,
    MEFC_LANES_ADJACENT_V61_V4_EQ6L,
    MEFC_LANES_ADJACENT_V11_V4_EQ6L,
    MEFC_LANES_ADJACENT_V61_V6_EQ6L,
    MEFC_LANES_ADJACENT_V11_V5_EQ6L
};

union MEFC_raw_Lanes_Adjacent_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Lanes_Adjacent_v10_V1_EQ4_S[MEFC_LANES_ADJACENT_V10_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Lanes_Adjacent_v11_V2_EQ6L_S[MEFC_LANES_ADJACENT_V11_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Lanes_Adjacent_v11_V3_EQ4_S[MEFC_LANES_ADJACENT_V11_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Adjacent_v61_V4_EQ6L_S[MEFC_LANES_ADJACENT_V61_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Adjacent_v11_V4_EQ6L_S[MEFC_LANES_ADJACENT_V11_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Lanes_Adjacent_v61_V6_EQ6L_S[MEFC_LANES_ADJACENT_V61_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Lanes_Adjacent_v11_V5_EQ6L_S[MEFC_LANES_ADJACENT_V11_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_LANES_ADJACENT_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Lanes_Adjacent_U))

union MEFC_Lanes_Adjacent_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Lanes_Adjacent_v10_V1_EQ4_S lanes_adjacent_v10_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Lanes_Adjacent_v11_V2_EQ6L_S lanes_adjacent_v11_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Lanes_Adjacent_v11_V3_EQ4_S lanes_adjacent_v11_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Adjacent_v61_V4_EQ6L_S lanes_adjacent_v61_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Adjacent_v11_V4_EQ6L_S lanes_adjacent_v11_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Lanes_Adjacent_v61_V6_EQ6L_S lanes_adjacent_v61_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Lanes_Adjacent_v11_V5_EQ6L_S lanes_adjacent_v11_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Lanes_Adjacent_S
{
    union MEFC_Lanes_Adjacent_Data_U data;
    enum MEFC_Lanes_Adjacent_E version;
};

enum MEFC_Lanes_Host_E
{
    MEFC_LANES_HOST_V_UNKNOWN = 0,
    MEFC_LANES_HOST_V11_V1_EQ4,
    MEFC_LANES_HOST_V13_V2_EQ6L,
    MEFC_LANES_HOST_V14_V3_EQ4,
    MEFC_LANES_HOST_V13_V3_EQ4,
    MEFC_LANES_HOST_V63_V4_EQ6L,
    MEFC_LANES_HOST_V13_V4_EQ6L,
    MEFC_LANES_HOST_V14_V4_EQ6L,
    MEFC_LANES_HOST_V63_V6_EQ6L,
    MEFC_LANES_HOST_V14_V5_EQ6L
};

union MEFC_raw_Lanes_Host_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Lanes_Host_v11_V1_EQ4_S[MEFC_LANES_HOST_V11_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Lanes_Host_v13_V2_EQ6L_S[MEFC_LANES_HOST_V13_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Lanes_Host_v14_V3_EQ4_S[MEFC_LANES_HOST_V14_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Lanes_Host_v13_V3_EQ4_S[MEFC_LANES_HOST_V13_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Host_v63_V4_EQ6L_S[MEFC_LANES_HOST_V63_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Host_v13_V4_EQ6L_S[MEFC_LANES_HOST_V13_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Host_v14_V4_EQ6L_S[MEFC_LANES_HOST_V14_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Lanes_Host_v63_V6_EQ6L_S[MEFC_LANES_HOST_V63_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Lanes_Host_v14_V5_EQ6L_S[MEFC_LANES_HOST_V14_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_LANES_HOST_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Lanes_Host_U))

union MEFC_Lanes_Host_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Lanes_Host_v11_V1_EQ4_S lanes_host_v11_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Lanes_Host_v13_V2_EQ6L_S lanes_host_v13_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Lanes_Host_v14_V3_EQ4_S lanes_host_v14_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Lanes_Host_v13_V3_EQ4_S lanes_host_v13_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Host_v63_V4_EQ6L_S lanes_host_v63_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Host_v13_V4_EQ6L_S lanes_host_v13_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Host_v14_V4_EQ6L_S lanes_host_v14_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Lanes_Host_v63_V6_EQ6L_S lanes_host_v63_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Lanes_Host_v14_V5_EQ6L_S lanes_host_v14_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Lanes_Host_S
{
    union MEFC_Lanes_Host_Data_U data;
    enum MEFC_Lanes_Host_E version;
};

enum MEFC_Lanes_Road_Edge_E
{
    MEFC_LANES_ROAD_EDGE_V_UNKNOWN = 0,
    MEFC_LANES_ROAD_EDGE_V13_V1_EQ4,
    MEFC_LANES_ROAD_EDGE_V15_V2_EQ6L,
    MEFC_LANES_ROAD_EDGE_V15_V3_EQ4,
    MEFC_LANES_ROAD_EDGE_V65_V4_EQ6L,
    MEFC_LANES_ROAD_EDGE_V15_V4_EQ6L,
    MEFC_LANES_ROAD_EDGE_V65_V6_EQ6L,
    MEFC_LANES_ROAD_EDGE_V15_V5_EQ6L
};

union MEFC_raw_Lanes_Road_Edge_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Lanes_Road_Edge_v13_V1_EQ4_S[MEFC_LANES_ROAD_EDGE_V13_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Lanes_Road_Edge_v15_V2_EQ6L_S[MEFC_LANES_ROAD_EDGE_V15_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Lanes_Road_Edge_v15_V3_EQ4_S[MEFC_LANES_ROAD_EDGE_V15_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Road_Edge_v65_V4_EQ6L_S[MEFC_LANES_ROAD_EDGE_V65_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Road_Edge_v15_V4_EQ6L_S[MEFC_LANES_ROAD_EDGE_V15_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Lanes_Road_Edge_v65_V6_EQ6L_S[MEFC_LANES_ROAD_EDGE_V65_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Lanes_Road_Edge_v15_V5_EQ6L_S[MEFC_LANES_ROAD_EDGE_V15_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_LANES_ROAD_EDGE_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Lanes_Road_Edge_U))

union MEFC_Lanes_Road_Edge_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Lanes_Road_Edge_v13_V1_EQ4_S lanes_road_edge_v13_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Lanes_Road_Edge_v15_V2_EQ6L_S lanes_road_edge_v15_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Lanes_Road_Edge_v15_V3_EQ4_S lanes_road_edge_v15_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Road_Edge_v65_V4_EQ6L_S lanes_road_edge_v65_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Road_Edge_v15_V4_EQ6L_S lanes_road_edge_v15_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Lanes_Road_Edge_v65_V6_EQ6L_S lanes_road_edge_v65_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Lanes_Road_Edge_v15_V5_EQ6L_S lanes_road_edge_v15_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Lanes_Road_Edge_S
{
    union MEFC_Lanes_Road_Edge_Data_U data;
    enum MEFC_Lanes_Road_Edge_E version;
};

enum MEFC_DS_Traffic_Signs_E
{
    MEFC_DS_TRAFFIC_SIGNS_V_UNKNOWN = 0,
    MEFC_DS_TRAFFIC_SIGNS_V6_V1_EQ4,
    MEFC_DS_TRAFFIC_SIGNS_V8_V2_EQ6L,
    MEFC_DS_TRAFFIC_SIGNS_V10_V3_EQ4,
    MEFC_DS_TRAFFIC_SIGNS_V9_V4_EQ6L,
    MEFC_DS_TRAFFIC_SIGNS_V10_V4_EQ6L,
    MEFC_DS_TRAFFIC_SIGNS_V10_V6_EQ6L,
    MEFC_DS_TRAFFIC_SIGNS_V12_V5_EQ6L
};

union MEFC_raw_DS_Traffic_Signs_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_DS_Traffic_Signs_v6_V1_EQ4_S[MEFC_DS_TRAFFIC_SIGNS_V6_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_DS_Traffic_Signs_v8_V2_EQ6L_S[MEFC_DS_TRAFFIC_SIGNS_V8_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_DS_Traffic_Signs_v10_V3_EQ4_S[MEFC_DS_TRAFFIC_SIGNS_V10_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_DS_Traffic_Signs_v9_V4_EQ6L_S[MEFC_DS_TRAFFIC_SIGNS_V9_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_DS_Traffic_Signs_v10_V4_EQ6L_S[MEFC_DS_TRAFFIC_SIGNS_V10_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_DS_Traffic_Signs_v10_V6_EQ6L_S[MEFC_DS_TRAFFIC_SIGNS_V10_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_DS_Traffic_Signs_v12_V5_EQ6L_S[MEFC_DS_TRAFFIC_SIGNS_V12_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_DS_TRAFFIC_SIGNS_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_DS_Traffic_Signs_U))

union MEFC_DS_Traffic_Signs_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_DS_Traffic_Signs_v6_V1_EQ4_S ds_traffic_signs_v6_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_DS_Traffic_Signs_v8_V2_EQ6L_S ds_traffic_signs_v8_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_DS_Traffic_Signs_v10_V3_EQ4_S ds_traffic_signs_v10_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_DS_Traffic_Signs_v9_V4_EQ6L_S ds_traffic_signs_v9_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_DS_Traffic_Signs_v10_V4_EQ6L_S ds_traffic_signs_v10_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_DS_Traffic_Signs_v10_V6_EQ6L_S ds_traffic_signs_v10_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_DS_Traffic_Signs_v12_V5_EQ6L_S ds_traffic_signs_v12_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_DS_Traffic_Signs_S
{
    union MEFC_DS_Traffic_Signs_Data_U data;
    enum MEFC_DS_Traffic_Signs_E version;
};

enum MEFC_Car_Sensor_E
{
    MEFC_CAR_SENSOR_V_UNKNOWN = 0,
    MEFC_CAR_SENSOR_V15_V1_EQ4,
    MEFC_CAR_SENSOR_V19_V2_EQ6L,
    MEFC_CAR_SENSOR_V20_V3_EQ4,
    MEFC_CAR_SENSOR_V19_V3_EQ4,
    MEFC_CAR_SENSOR_V19_V4_EQ6L,
    MEFC_CAR_SENSOR_V19_V6_EQ6L,
    MEFC_CAR_SENSOR_V22_V5_EQ6L
};

union MEFC_raw_Car_Sensor_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Car_Sensor_v15_V1_EQ4_S[MEFC_CAR_SENSOR_V15_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Car_Sensor_v19_V2_EQ6L_S[MEFC_CAR_SENSOR_V19_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Car_Sensor_v20_V3_EQ4_S[MEFC_CAR_SENSOR_V20_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Car_Sensor_v19_V3_EQ4_S[MEFC_CAR_SENSOR_V19_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Car_Sensor_v19_V4_EQ6L_S[MEFC_CAR_SENSOR_V19_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Car_Sensor_v19_V6_EQ6L_S[MEFC_CAR_SENSOR_V19_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Car_Sensor_v22_V5_EQ6L_S[MEFC_CAR_SENSOR_V22_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CAR_SENSOR_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Car_Sensor_U))

union MEFC_Car_Sensor_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Car_Sensor_v15_V1_EQ4_S car_sensor_v15_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Car_Sensor_v19_V2_EQ6L_S car_sensor_v19_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Car_Sensor_v20_V3_EQ4_S car_sensor_v20_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Car_Sensor_v19_V3_EQ4_S car_sensor_v19_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Car_Sensor_v19_V4_EQ6L_S car_sensor_v19_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Car_Sensor_v19_V6_EQ6L_S car_sensor_v19_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Car_Sensor_v22_V5_EQ6L_S car_sensor_v22_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Car_Sensor_S
{
    union MEFC_Car_Sensor_Data_U data;
    enum MEFC_Car_Sensor_E version;
};

enum MEFC_Application_Message_E
{
    MEFC_APPLICATION_MESSAGE_V_UNKNOWN = 0,
    MEFC_APPLICATION_MESSAGE_V22_V1_EQ4,
    MEFC_APPLICATION_MESSAGE_V27_V3_EQ4,
    MEFC_APPLICATION_MESSAGE_V26_V3_EQ4
};

union MEFC_raw_Application_Message_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Application_Message_v22_V1_EQ4_S[MEFC_APPLICATION_MESSAGE_V22_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Application_Message_v27_V3_EQ4_S[MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Application_Message_v26_V3_EQ4_S[MEFC_APPLICATION_MESSAGE_V26_V3_EQ4_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_APPLICATION_MESSAGE_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Application_Message_U))

union MEFC_Application_Message_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Application_Message_v22_V1_EQ4_S application_message_v22_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Application_Message_v27_V3_EQ4_S application_message_v27_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Application_Message_v26_V3_EQ4_S application_message_v26_V3_EQ4;
#endif
    u8 dummy;
};
struct MEFC_Application_Message_S
{
    union MEFC_Application_Message_Data_U data;
    enum MEFC_Application_Message_E version;
};

enum MEFC_Calibration_Dynamic_E
{
    MEFC_CALIBRATION_DYNAMIC_V_UNKNOWN = 0,
    MEFC_CALIBRATION_DYNAMIC_V7_V1_EQ4,
    MEFC_CALIBRATION_DYNAMIC_V7_V3_EQ4
};

union MEFC_raw_Calibration_Dynamic_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Calibration_Dynamic_v7_V1_EQ4_S[MEFC_CALIBRATION_DYNAMIC_V7_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Calibration_Dynamic_v7_V3_EQ4_S[MEFC_CALIBRATION_DYNAMIC_V7_V3_EQ4_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CALIBRATION_DYNAMIC_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Calibration_Dynamic_U))

union MEFC_Calibration_Dynamic_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Calibration_Dynamic_v7_V1_EQ4_S calibration_dynamic_v7_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Calibration_Dynamic_v7_V3_EQ4_S calibration_dynamic_v7_V3_EQ4;
#endif
    u8 dummy;
};
struct MEFC_Calibration_Dynamic_S
{
    union MEFC_Calibration_Dynamic_Data_U data;
    enum MEFC_Calibration_Dynamic_E version;
};

enum MEFC_FCF_CV_DYN_E
{
    MEFC_FCF_CV_DYN_V_UNKNOWN = 0,
    MEFC_FCF_CV_DYN_V1_V1_EQ4,
    MEFC_FCF_CV_DYN_V1_V2_EQ6L,
    MEFC_FCF_CV_DYN_V2_V3_EQ4,
    MEFC_FCF_CV_DYN_V1_V3_EQ4,
    MEFC_FCF_CV_DYN_V1_V4_EQ6L,
    MEFC_FCF_CV_DYN_V3_V4_EQ6L,
    MEFC_FCF_CV_DYN_V4_V6_EQ6L,
    MEFC_FCF_CV_DYN_V5_V5_EQ6L
};

union MEFC_raw_FCF_CV_DYN_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_FCF_CV_DYN_v1_V1_EQ4_S[MEFC_FCF_CV_DYN_V1_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_FCF_CV_DYN_v1_V2_EQ6L_S[MEFC_FCF_CV_DYN_V1_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_FCF_CV_DYN_v2_V3_EQ4_S[MEFC_FCF_CV_DYN_V2_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_FCF_CV_DYN_v1_V3_EQ4_S[MEFC_FCF_CV_DYN_V1_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_CV_DYN_v1_V4_EQ6L_S[MEFC_FCF_CV_DYN_V1_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_CV_DYN_v3_V4_EQ6L_S[MEFC_FCF_CV_DYN_V3_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_FCF_CV_DYN_v4_V6_EQ6L_S[MEFC_FCF_CV_DYN_V4_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_FCF_CV_DYN_v5_V5_EQ6L_S[MEFC_FCF_CV_DYN_V5_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_FCF_CV_DYN_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_FCF_CV_DYN_U))

union MEFC_FCF_CV_DYN_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_FCF_CV_DYN_v1_V1_EQ4_S fcf_cv_dyn_v1_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_FCF_CV_DYN_v1_V2_EQ6L_S fcf_cv_dyn_v1_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_FCF_CV_DYN_v2_V3_EQ4_S fcf_cv_dyn_v2_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_FCF_CV_DYN_v1_V3_EQ4_S fcf_cv_dyn_v1_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_CV_DYN_v1_V4_EQ6L_S fcf_cv_dyn_v1_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_CV_DYN_v3_V4_EQ6L_S fcf_cv_dyn_v3_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_FCF_CV_DYN_v4_V6_EQ6L_S fcf_cv_dyn_v4_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_FCF_CV_DYN_v5_V5_EQ6L_S fcf_cv_dyn_v5_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_FCF_CV_DYN_S
{
    union MEFC_FCF_CV_DYN_Data_U data;
    enum MEFC_FCF_CV_DYN_E version;
};

enum MEFC_FCF_VD_DYN_E
{
    MEFC_FCF_VD_DYN_V_UNKNOWN = 0,
    MEFC_FCF_VD_DYN_V3_V1_EQ4,
    MEFC_FCF_VD_DYN_V4_V2_EQ6L,
    MEFC_FCF_VD_DYN_V5_V3_EQ4,
    MEFC_FCF_VD_DYN_V4_V3_EQ4,
    MEFC_FCF_VD_DYN_V4_V4_EQ6L,
    MEFC_FCF_VD_DYN_V5_V4_EQ6L,
    MEFC_FCF_VD_DYN_V6_V6_EQ6L,
    MEFC_FCF_VD_DYN_V8_V5_EQ6L
};

union MEFC_raw_FCF_VD_DYN_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_FCF_VD_DYN_v3_V1_EQ4_S[MEFC_FCF_VD_DYN_V3_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_FCF_VD_DYN_v4_V2_EQ6L_S[MEFC_FCF_VD_DYN_V4_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_FCF_VD_DYN_v5_V3_EQ4_S[MEFC_FCF_VD_DYN_V5_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_FCF_VD_DYN_v4_V3_EQ4_S[MEFC_FCF_VD_DYN_V4_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_VD_DYN_v4_V4_EQ6L_S[MEFC_FCF_VD_DYN_V4_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_VD_DYN_v5_V4_EQ6L_S[MEFC_FCF_VD_DYN_V5_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_FCF_VD_DYN_v6_V6_EQ6L_S[MEFC_FCF_VD_DYN_V6_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_FCF_VD_DYN_v8_V5_EQ6L_S[MEFC_FCF_VD_DYN_V8_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_FCF_VD_DYN_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_FCF_VD_DYN_U))

union MEFC_FCF_VD_DYN_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_FCF_VD_DYN_v3_V1_EQ4_S fcf_vd_dyn_v3_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_FCF_VD_DYN_v4_V2_EQ6L_S fcf_vd_dyn_v4_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_FCF_VD_DYN_v5_V3_EQ4_S fcf_vd_dyn_v5_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_FCF_VD_DYN_v4_V3_EQ4_S fcf_vd_dyn_v4_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_VD_DYN_v4_V4_EQ6L_S fcf_vd_dyn_v4_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_VD_DYN_v5_V4_EQ6L_S fcf_vd_dyn_v5_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_FCF_VD_DYN_v6_V6_EQ6L_S fcf_vd_dyn_v6_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_FCF_VD_DYN_v8_V5_EQ6L_S fcf_vd_dyn_v8_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_FCF_VD_DYN_S
{
    union MEFC_FCF_VD_DYN_Data_U data;
    enum MEFC_FCF_VD_DYN_E version;
};

enum MEFC_FCF_VRU_DYN_E
{
    MEFC_FCF_VRU_DYN_V_UNKNOWN = 0,
    MEFC_FCF_VRU_DYN_V2_V1_EQ4,
    MEFC_FCF_VRU_DYN_V2_V2_EQ6L,
    MEFC_FCF_VRU_DYN_V2_V3_EQ4,
    MEFC_FCF_VRU_DYN_V2_V4_EQ6L,
    MEFC_FCF_VRU_DYN_V3_V4_EQ6L,
    MEFC_FCF_VRU_DYN_V4_V6_EQ6L,
    MEFC_FCF_VRU_DYN_V5_V5_EQ6L
};

union MEFC_raw_FCF_VRU_DYN_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_FCF_VRU_DYN_v2_V1_EQ4_S[MEFC_FCF_VRU_DYN_V2_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_FCF_VRU_DYN_v2_V2_EQ6L_S[MEFC_FCF_VRU_DYN_V2_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_FCF_VRU_DYN_v2_V3_EQ4_S[MEFC_FCF_VRU_DYN_V2_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_VRU_DYN_v2_V4_EQ6L_S[MEFC_FCF_VRU_DYN_V2_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_FCF_VRU_DYN_v3_V4_EQ6L_S[MEFC_FCF_VRU_DYN_V3_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_FCF_VRU_DYN_v4_V6_EQ6L_S[MEFC_FCF_VRU_DYN_V4_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_FCF_VRU_DYN_v5_V5_EQ6L_S[MEFC_FCF_VRU_DYN_V5_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_FCF_VRU_DYN_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_FCF_VRU_DYN_U))

union MEFC_FCF_VRU_DYN_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_FCF_VRU_DYN_v2_V1_EQ4_S fcf_vru_dyn_v2_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_FCF_VRU_DYN_v2_V2_EQ6L_S fcf_vru_dyn_v2_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_FCF_VRU_DYN_v2_V3_EQ4_S fcf_vru_dyn_v2_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_VRU_DYN_v2_V4_EQ6L_S fcf_vru_dyn_v2_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_FCF_VRU_DYN_v3_V4_EQ6L_S fcf_vru_dyn_v3_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_FCF_VRU_DYN_v4_V6_EQ6L_S fcf_vru_dyn_v4_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_FCF_VRU_DYN_v5_V5_EQ6L_S fcf_vru_dyn_v5_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_FCF_VRU_DYN_S
{
    union MEFC_FCF_VRU_DYN_Data_U data;
    enum MEFC_FCF_VRU_DYN_E version;
};

enum MEFC_Environment_Init_E
{
    MEFC_ENVIRONMENT_INIT_V_UNKNOWN = 0,
    MEFC_ENVIRONMENT_INIT_V8_V1_EQ4,
    MEFC_ENVIRONMENT_INIT_V9_V2_EQ6L,
    MEFC_ENVIRONMENT_INIT_V11_V3_EQ4,
    MEFC_ENVIRONMENT_INIT_V9_V3_EQ4,
    MEFC_ENVIRONMENT_INIT_V11_V4_EQ6L,
    MEFC_ENVIRONMENT_INIT_V10_V4_EQ6L,
    MEFC_ENVIRONMENT_INIT_V11_V6_EQ6L,
    MEFC_ENVIRONMENT_INIT_V11_V5_EQ6L
};

union MEFC_raw_Environment_Init_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Environment_Init_v8_V1_EQ4_S[MEFC_ENVIRONMENT_INIT_V8_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Environment_Init_v9_V2_EQ6L_S[MEFC_ENVIRONMENT_INIT_V9_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Environment_Init_v11_V3_EQ4_S[MEFC_ENVIRONMENT_INIT_V11_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Environment_Init_v9_V3_EQ4_S[MEFC_ENVIRONMENT_INIT_V9_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Environment_Init_v11_V4_EQ6L_S[MEFC_ENVIRONMENT_INIT_V11_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Environment_Init_v10_V4_EQ6L_S[MEFC_ENVIRONMENT_INIT_V10_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Environment_Init_v11_V6_EQ6L_S[MEFC_ENVIRONMENT_INIT_V11_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Environment_Init_v11_V5_EQ6L_S[MEFC_ENVIRONMENT_INIT_V11_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_ENVIRONMENT_INIT_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Environment_Init_U))

union MEFC_Environment_Init_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Environment_Init_v8_V1_EQ4_S environment_init_v8_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Environment_Init_v9_V2_EQ6L_S environment_init_v9_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Environment_Init_v11_V3_EQ4_S environment_init_v11_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Environment_Init_v9_V3_EQ4_S environment_init_v9_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Environment_Init_v11_V4_EQ6L_S environment_init_v11_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Environment_Init_v10_V4_EQ6L_S environment_init_v10_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Environment_Init_v11_V6_EQ6L_S environment_init_v11_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Environment_Init_v11_V5_EQ6L_S environment_init_v11_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Environment_Init_S
{
    union MEFC_Environment_Init_Data_U data;
    enum MEFC_Environment_Init_E version;
};

enum MEFC_Calibration_SPC_E
{
    MEFC_CALIBRATION_SPC_V_UNKNOWN = 0,
    MEFC_CALIBRATION_SPC_V4_V1_EQ4,
    MEFC_CALIBRATION_SPC_V4_V3_EQ4
};

union MEFC_raw_Calibration_SPC_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Calibration_SPC_v4_V1_EQ4_S[MEFC_CALIBRATION_SPC_V4_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Calibration_SPC_v4_V3_EQ4_S[MEFC_CALIBRATION_SPC_V4_V3_EQ4_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CALIBRATION_SPC_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Calibration_SPC_U))

union MEFC_Calibration_SPC_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Calibration_SPC_v4_V1_EQ4_S calibration_spc_v4_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Calibration_SPC_v4_V3_EQ4_S calibration_spc_v4_V3_EQ4;
#endif
    u8 dummy;
};
struct MEFC_Calibration_SPC_S
{
    union MEFC_Calibration_SPC_Data_U data;
    enum MEFC_Calibration_SPC_E version;
};

enum MEFC_Calibration_Static_E
{
    MEFC_CALIBRATION_STATIC_V_UNKNOWN = 0,
    MEFC_CALIBRATION_STATIC_V4_V1_EQ4,
    MEFC_CALIBRATION_STATIC_V4_V3_EQ4
};

union MEFC_raw_Calibration_Static_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Calibration_Static_v4_V1_EQ4_S[MEFC_CALIBRATION_STATIC_V4_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Calibration_Static_v4_V3_EQ4_S[MEFC_CALIBRATION_STATIC_V4_V3_EQ4_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CALIBRATION_STATIC_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Calibration_Static_U))

union MEFC_Calibration_Static_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Calibration_Static_v4_V1_EQ4_S calibration_static_v4_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Calibration_Static_v4_V3_EQ4_S calibration_static_v4_V3_EQ4;
#endif
    u8 dummy;
};
struct MEFC_Calibration_Static_S
{
    union MEFC_Calibration_Static_Data_U data;
    enum MEFC_Calibration_Static_E version;
};

enum MEFC_Fail_Safe_E
{
    MEFC_FAIL_SAFE_V_UNKNOWN = 0,
    MEFC_FAIL_SAFE_V7_V1_EQ4,
    MEFC_FAIL_SAFE_V9_V2_EQ6L,
    MEFC_FAIL_SAFE_V9_V3_EQ4,
    MEFC_FAIL_SAFE_V9_V4_EQ6L,
    MEFC_FAIL_SAFE_V9_V6_EQ6L,
    MEFC_FAIL_SAFE_V9_V5_EQ6L
};

union MEFC_raw_Fail_Safe_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    u8 raw_MEFC_Fail_Safe_v7_V1_EQ4_S[MEFC_FAIL_SAFE_V7_V1_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Fail_Safe_v9_V2_EQ6L_S[MEFC_FAIL_SAFE_V9_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Fail_Safe_v9_V3_EQ4_S[MEFC_FAIL_SAFE_V9_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Fail_Safe_v9_V4_EQ6L_S[MEFC_FAIL_SAFE_V9_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Fail_Safe_v9_V6_EQ6L_S[MEFC_FAIL_SAFE_V9_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Fail_Safe_v9_V5_EQ6L_S[MEFC_FAIL_SAFE_V9_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_FAIL_SAFE_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Fail_Safe_U))

union MEFC_Fail_Safe_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V1_EQ4)
    struct MEFC_Fail_Safe_v7_V1_EQ4_S fail_safe_v7_V1_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Fail_Safe_v9_V2_EQ6L_S fail_safe_v9_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Fail_Safe_v9_V3_EQ4_S fail_safe_v9_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Fail_Safe_v9_V4_EQ6L_S fail_safe_v9_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Fail_Safe_v9_V6_EQ6L_S fail_safe_v9_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Fail_Safe_v9_V5_EQ6L_S fail_safe_v9_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Fail_Safe_S
{
    union MEFC_Fail_Safe_Data_U data;
    enum MEFC_Fail_Safe_E version;
};

enum MEFC_Construction_Area_E
{
    MEFC_CONSTRUCTION_AREA_V_UNKNOWN = 0,
    MEFC_CONSTRUCTION_AREA_V13_V2_EQ6L,
    MEFC_CONSTRUCTION_AREA_V13_V4_EQ6L,
    MEFC_CONSTRUCTION_AREA_V13_V5_EQ6L
};

union MEFC_raw_Construction_Area_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Construction_Area_v13_V2_EQ6L_S[MEFC_CONSTRUCTION_AREA_V13_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Construction_Area_v13_V4_EQ6L_S[MEFC_CONSTRUCTION_AREA_V13_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Construction_Area_v13_V5_EQ6L_S[MEFC_CONSTRUCTION_AREA_V13_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CONSTRUCTION_AREA_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Construction_Area_U))

union MEFC_Construction_Area_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Construction_Area_v13_V2_EQ6L_S construction_area_v13_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Construction_Area_v13_V4_EQ6L_S construction_area_v13_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Construction_Area_v13_V5_EQ6L_S construction_area_v13_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Construction_Area_S
{
    union MEFC_Construction_Area_Data_U data;
    enum MEFC_Construction_Area_E version;
};

enum MEFC_Lanes_Applications_E
{
    MEFC_LANES_APPLICATIONS_V_UNKNOWN = 0,
    MEFC_LANES_APPLICATIONS_V14_V2_EQ6L,
    MEFC_LANES_APPLICATIONS_V14_V3_EQ4,
    MEFC_LANES_APPLICATIONS_V64_V4_EQ6L,
    MEFC_LANES_APPLICATIONS_V14_V4_EQ6L,
    MEFC_LANES_APPLICATIONS_V64_V6_EQ6L,
    MEFC_LANES_APPLICATIONS_V14_V5_EQ6L
};

union MEFC_raw_Lanes_Applications_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Lanes_Applications_v14_V2_EQ6L_S[MEFC_LANES_APPLICATIONS_V14_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    u8 raw_MEFC_Lanes_Applications_v14_V3_EQ4_S[MEFC_LANES_APPLICATIONS_V14_V3_EQ4_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Applications_v64_V4_EQ6L_S[MEFC_LANES_APPLICATIONS_V64_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Lanes_Applications_v14_V4_EQ6L_S[MEFC_LANES_APPLICATIONS_V14_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Lanes_Applications_v64_V6_EQ6L_S[MEFC_LANES_APPLICATIONS_V64_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Lanes_Applications_v14_V5_EQ6L_S[MEFC_LANES_APPLICATIONS_V14_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_LANES_APPLICATIONS_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Lanes_Applications_U))

union MEFC_Lanes_Applications_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Lanes_Applications_v14_V2_EQ6L_S lanes_applications_v14_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V3_EQ4)
    struct MEFC_Lanes_Applications_v14_V3_EQ4_S lanes_applications_v14_V3_EQ4;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Applications_v64_V4_EQ6L_S lanes_applications_v64_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Lanes_Applications_v14_V4_EQ6L_S lanes_applications_v14_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Lanes_Applications_v64_V6_EQ6L_S lanes_applications_v64_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Lanes_Applications_v14_V5_EQ6L_S lanes_applications_v14_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Lanes_Applications_S
{
    union MEFC_Lanes_Applications_Data_U data;
    enum MEFC_Lanes_Applications_E version;
};

enum MEFC_Application_Message_EQ5_E
{
    MEFC_APPLICATION_MESSAGE_EQ5_V_UNKNOWN = 0,
    MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L,
    MEFC_APPLICATION_MESSAGE_EQ5_V33_V4_EQ6L,
    MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L,
    MEFC_APPLICATION_MESSAGE_EQ5_V32_V4_EQ6L,
    MEFC_APPLICATION_MESSAGE_EQ5_V33_V6_EQ6L,
    MEFC_APPLICATION_MESSAGE_EQ5_V33_V5_EQ6L
};

union MEFC_raw_Application_Message_EQ5_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v31_V2_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v33_V4_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V33_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v31_V4_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v32_V4_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V32_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v33_V6_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V33_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Application_Message_EQ5_v33_V5_EQ6L_S[MEFC_APPLICATION_MESSAGE_EQ5_V33_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_APPLICATION_MESSAGE_EQ5_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Application_Message_EQ5_U))

union MEFC_Application_Message_EQ5_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Application_Message_EQ5_v31_V2_EQ6L_S application_message_eq5_v31_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Application_Message_EQ5_v33_V4_EQ6L_S application_message_eq5_v33_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Application_Message_EQ5_v31_V4_EQ6L_S application_message_eq5_v31_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Application_Message_EQ5_v32_V4_EQ6L_S application_message_eq5_v32_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Application_Message_EQ5_v33_V6_EQ6L_S application_message_eq5_v33_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Application_Message_EQ5_v33_V5_EQ6L_S application_message_eq5_v33_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Application_Message_EQ5_S
{
    union MEFC_Application_Message_EQ5_Data_U data;
    enum MEFC_Application_Message_EQ5_E version;
};

enum MEFC_Calibration_Output_E
{
    MEFC_CALIBRATION_OUTPUT_V_UNKNOWN = 0,
    MEFC_CALIBRATION_OUTPUT_V7_V2_EQ6L,
    MEFC_CALIBRATION_OUTPUT_V7_V4_EQ6L,
    MEFC_CALIBRATION_OUTPUT_V7_V6_EQ6L,
    MEFC_CALIBRATION_OUTPUT_V8_V5_EQ6L
};

union MEFC_raw_Calibration_Output_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Calibration_Output_v7_V2_EQ6L_S[MEFC_CALIBRATION_OUTPUT_V7_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Calibration_Output_v7_V4_EQ6L_S[MEFC_CALIBRATION_OUTPUT_V7_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Calibration_Output_v7_V6_EQ6L_S[MEFC_CALIBRATION_OUTPUT_V7_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Calibration_Output_v8_V5_EQ6L_S[MEFC_CALIBRATION_OUTPUT_V8_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CALIBRATION_OUTPUT_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Calibration_Output_U))

union MEFC_Calibration_Output_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Calibration_Output_v7_V2_EQ6L_S calibration_output_v7_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Calibration_Output_v7_V4_EQ6L_S calibration_output_v7_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Calibration_Output_v7_V6_EQ6L_S calibration_output_v7_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Calibration_Output_v8_V5_EQ6L_S calibration_output_v8_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Calibration_Output_S
{
    union MEFC_Calibration_Output_Data_U data;
    enum MEFC_Calibration_Output_E version;
};

enum MEFC_Calibration_To_Save_E
{
    MEFC_CALIBRATION_TO_SAVE_V_UNKNOWN = 0,
    MEFC_CALIBRATION_TO_SAVE_V5_V2_EQ6L,
    MEFC_CALIBRATION_TO_SAVE_V5_V4_EQ6L,
    MEFC_CALIBRATION_TO_SAVE_V5_V6_EQ6L,
    MEFC_CALIBRATION_TO_SAVE_V7_V5_EQ6L
};

union MEFC_raw_Calibration_To_Save_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    u8 raw_MEFC_Calibration_To_Save_v5_V2_EQ6L_S[MEFC_CALIBRATION_TO_SAVE_V5_V2_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    u8 raw_MEFC_Calibration_To_Save_v5_V4_EQ6L_S[MEFC_CALIBRATION_TO_SAVE_V5_V4_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    u8 raw_MEFC_Calibration_To_Save_v5_V6_EQ6L_S[MEFC_CALIBRATION_TO_SAVE_V5_V6_EQ6L_SIZE_MAX];
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Calibration_To_Save_v7_V5_EQ6L_S[MEFC_CALIBRATION_TO_SAVE_V7_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_CALIBRATION_TO_SAVE_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Calibration_To_Save_U))

union MEFC_Calibration_To_Save_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V2_EQ6L)
    struct MEFC_Calibration_To_Save_v5_V2_EQ6L_S calibration_to_save_v5_V2_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V4_EQ6L)
    struct MEFC_Calibration_To_Save_v5_V4_EQ6L_S calibration_to_save_v5_V4_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V6_EQ6L)
    struct MEFC_Calibration_To_Save_v5_V6_EQ6L_S calibration_to_save_v5_V6_EQ6L;
#endif
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Calibration_To_Save_v7_V5_EQ6L_S calibration_to_save_v7_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Calibration_To_Save_S
{
    union MEFC_Calibration_To_Save_Data_U data;
    enum MEFC_Calibration_To_Save_E version;
};

enum MEFC_Objects_SRD_E
{
    MEFC_OBJECTS_SRD_V_UNKNOWN = 0,
    MEFC_OBJECTS_SRD_V7_V5_EQ6L
};

union MEFC_raw_Objects_SRD_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_Objects_SRD_v7_V5_EQ6L_S[MEFC_OBJECTS_SRD_V7_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_OBJECTS_SRD_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_Objects_SRD_U))

union MEFC_Objects_SRD_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_Objects_SRD_v7_V5_EQ6L_S objects_srd_v7_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_Objects_SRD_S
{
    union MEFC_Objects_SRD_Data_U data;
    enum MEFC_Objects_SRD_E version;
};

enum MEFC_FCF_AES_DYN_E
{
    MEFC_FCF_AES_DYN_V_UNKNOWN = 0,
    MEFC_FCF_AES_DYN_V3_V5_EQ6L
};

union MEFC_raw_FCF_AES_DYN_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    u8 raw_MEFC_FCF_AES_DYN_v3_V5_EQ6L_S[MEFC_FCF_AES_DYN_V3_V5_EQ6L_SIZE_MAX];
#endif
    u8 dummy;
};

#define MEFC_FCF_AES_DYN_SIZE (MEFC_SERL_HEADER_SIZE + sizeof(union MEFC_raw_FCF_AES_DYN_U))

union MEFC_FCF_AES_DYN_Data_U
{
#if (A_DAS_MAP_MEFC_VERSION == 0) || (A_DAS_MAP_MEFC_VERSION == MEFC_VERSION_V5_EQ6L)
    struct MEFC_FCF_AES_DYN_v3_V5_EQ6L_S fcf_aes_dyn_v3_V5_EQ6L;
#endif
    u8 dummy;
};
struct MEFC_FCF_AES_DYN_S
{
    union MEFC_FCF_AES_DYN_Data_U data;
    enum MEFC_FCF_AES_DYN_E version;
};

#define MEFC_ALL_MESSAGES_SIZE ( 0 + \
                                 MEFC_COMMON_SIZE + \
                                 MEFC_OBJECTS_SIZE + \
                                 MEFC_LANES_ADJACENT_SIZE + \
                                 MEFC_LANES_HOST_SIZE + \
                                 MEFC_LANES_ROAD_EDGE_SIZE + \
                                 MEFC_DS_TRAFFIC_SIGNS_SIZE + \
                                 MEFC_CAR_SENSOR_SIZE + \
                                 MEFC_APPLICATION_MESSAGE_SIZE + \
                                 MEFC_CALIBRATION_DYNAMIC_SIZE + \
                                 MEFC_FCF_CV_DYN_SIZE + \
                                 MEFC_FCF_VD_DYN_SIZE + \
                                 MEFC_FCF_VRU_DYN_SIZE + \
                                 MEFC_ENVIRONMENT_INIT_SIZE + \
                                 MEFC_CALIBRATION_SPC_SIZE + \
                                 MEFC_CALIBRATION_STATIC_SIZE + \
                                 MEFC_FAIL_SAFE_SIZE + \
                                 MEFC_CONSTRUCTION_AREA_SIZE + \
                                 MEFC_LANES_APPLICATIONS_SIZE + \
                                 MEFC_APPLICATION_MESSAGE_EQ5_SIZE + \
                                 MEFC_CALIBRATION_OUTPUT_SIZE + \
                                 MEFC_CALIBRATION_TO_SAVE_SIZE + \
                                 MEFC_OBJECTS_SRD_SIZE + \
                                 MEFC_FCF_AES_DYN_SIZE )

struct MEFC_output_S
{
    struct MEFC_Common_S common;
    struct MEFC_Objects_S objects;
    struct MEFC_Lanes_Adjacent_S lanes_adjacent;
    struct MEFC_Lanes_Host_S lanes_host;
    struct MEFC_Lanes_Road_Edge_S lanes_road_edge;
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_DS_Traffic_Signs_S ds_traffic_signs;
#endif /* XFCEH_DBG_ENABLE */
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Car_Sensor_S car_sensor;
#endif /* XFCEH_DBG_ENABLE */
    struct MEFC_Application_Message_S application_message;
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Calibration_Dynamic_S calibration_dynamic;
#endif /* XFCEH_DBG_ENABLE */
    struct MEFC_FCF_CV_DYN_S fcf_cv_dyn;
    struct MEFC_FCF_VD_DYN_S fcf_vd_dyn;
    struct MEFC_FCF_VRU_DYN_S fcf_vru_dyn;
    struct MEFC_Environment_Init_S environment_init;
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Calibration_SPC_S calibration_spc;
#endif /* XFCEH_DBG_ENABLE */
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Calibration_Static_S calibration_static;
#endif /* XFCEH_DBG_ENABLE */
    struct MEFC_Fail_Safe_S fail_safe;
    struct MEFC_Construction_Area_S construction_area;
    struct MEFC_Lanes_Applications_S lanes_applications;
    struct MEFC_Application_Message_EQ5_S application_message_eq5;
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Calibration_Output_S calibration_output;
#endif /* XFCEH_DBG_ENABLE */
#ifdef XFCEH_DBG_ENABLE
    struct MEFC_Calibration_To_Save_S calibration_to_save;
#endif /* XFCEH_DBG_ENABLE */
    struct MEFC_Objects_SRD_S objects_srd;
    struct MEFC_FCF_AES_DYN_S fcf_aes_dyn;
#ifdef XDAS_DASTE_INTEGRATION
    u8 raw_msg_buffer[MEFC_ALL_MESSAGES_SIZE];
    u16 raw_msg_buffer_size;
#endif /* XDAS_DASTE_INTEGRATION */
};

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_TYPES_H */
