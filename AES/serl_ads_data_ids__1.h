#ifndef I_SERL_ADS_DATA_IDS_H
#define I_SERL_ADS_DATA_IDS_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif

struct SERL_ADS_data_id_S
{
    u16 id;
    u8 version;
};

#ifdef __cplusplus
#define ARRLEN(a, b) (sizeof(static_cast<struct a*>(0)->b) / sizeof(static_cast<struct a*>(0)->b[0]))
#else
#define ARRLEN(a,b) (sizeof(((struct a*)0)->b)/sizeof(((struct a*)0)->b[0]))
#endif

/* ********** Start: Info to be compressed ******** **
    ADSC_bus_input_S,601,0,142116C684979F81
    ADSC_longitud_control_S,602,0,D543C21EB2CE6047
    ADSC_lat_control_S,603,0,537061587D113262
    CASP_veh_input_signals_S,606,1,CA3D2F876287DE4
    CASP_driver_hmi_input_S,607,23,EFC53F795EC7BF81
    CASP_lot_torque_input_S,608,0,66A327D799151DDB
    CASP_lot_fusa_input_S,609,1,62101E7E3DE79895
    CASP_ext_aeb_ess_input_S,612,3,96ADAE1A3493B052
    CASP_accf_generic_input_S,615,6,7A39E15BD54853CF
    CASP_me4_ext_object_info_list_S,616,3,2687C65CE1C2BC3
    CASP_me4_common_info_S,617,0,4AEA8531073B565
    CASP_gen_dynamic_object_list_S,618,5,47B0C44011F8EE36
    CASP_gen_lane_boundaries_S,619,1,DC88BCAE9E2A88CD
    CASP_lat_fusa_input_S,620,0,8753D97EF18B1544
    CASP_adj_lane_object_info_S,622,7,95354E8C658E861
    CASP_traffic_rules_S,623,3,3B9DD5B271B2FD2
    CASP_me4_failsafe_S,624,0,212A29E8BE537EF
    CASP_map_horizon_info_S,627,5,EBC0531798ED75
    CASP_fused_speed_limit_info_S,628,0,FFB8C8E6D92F9410
    CASP_ext_collision_targets_S,629,1,6BBC1B15A6A718CF
    CASP_me4_traffic_sign_list_S,630,0,FB40A19EABBDC5
    CASP_traffic_signs_on_path_S,631,0,C96466C511C3AA5
    CASP_aes_ess_free_path_S,632,1,3A97AAA5C1B68A77
    CASP_dms_driver_state_S,633,0,4BD9B8CA6980D822
    CASP_temperature_sensor_input_S,634,0,EFDCCE54EAAFA85A
    CASP_longitud_control_S,640,2,89F1D0AB1C2579F0
    CASP_lot_torque_control_S,641,0,109D29914A25372
    CASP_lat_control_S,642,1,E085FEA88C632B4
    CASP_lot_fusa_output_S,643,3,462E721071B01763
    CASP_acc_speed_distance_info_S,645,2,F6E2801F9EC9B825
    CASP_acc_state_hmi_S,646,0,C06C468689DE1D1
    CASP_lat_func_S,647,9,6A227C9B9DC8AB51
    CASP_lat_fusa_output_S,648,0,4B10551F8F9976A3
    CASP_host_state_base_S,649,3,E9BD93215840DE84
    CASP_accf_generic_outputs_S,650,1,2B968D1EA49FFA
    CASP_emer_func_status_hmi_S,652,3,DF7D1129EC247857
    CASP_road_load_estimation_S,653,1,79F4FB3CC965F5A3
    CASP_ess_planning_status_S,654,3,34F3A28892F8413
    CASP_lat_status_S,655,1,6E91F975F2933AE
    CASP_dyn_obj_enrichment_list_S,656,9,4E374DAD3861426
    CASP_long_targets_S,657,21,2388637EDFC01C2D
    CASP_lcs_activation_data_S,659,1,4A8574807D106F52
    CASP_elk_activation_data_S,660,5,62F3753CCEC8BE1A
    CASP_common_lateral_act_data_S,661,2,F33BA72FE6B398A0
    CASP_road_model_S,662,11,79F582E04FCD5B19
    CASP_long_planning_S,663,19,8BB3F923DA7C5910
    CASP_lateral_planning_S,664,4,2B6A7F5B3FF86399
    CASP_slca_hmi_output_S,665,1,C22A7DF47F647E7
    CASP_oncoming_vehicles_info_S,666,2,1B6F04D7BE78DF2
    ROMO_dbg_data_S,3501,12,E2C8166680B7285F
    EFUL_dbg_data_S,3502,3,73A65C7CB70C86E
    ALFU_dbg_data_S,3503,10,45E2EFA05928B74
    ACCF_dbg_data_S,3504,4,ECF1B4F73ACBDAF
    RLES_dbg_data_S,3505,0,B0DAFF4C7A4231
    EGPR_dbg_data_S,3506,0,49D9A372BDA198C
    LOTQ_dbg_data_S,3507,1,189718881ADE6315
    FUSA_dbg_data_S,3508,1,2D44B445792472B
    LACT_dbg_data_S,3509,4,92A31ABF38B3898C
    LOCT_dbg_data_S,3510,14,9E195B98C6233199
    ESPL_dbg_data_S,3511,2,E6CEBA3418547B63
    LAAP_dbg_data_S,3512,14,1DEA474D2B0299F
    TRAC_dbg_data_S,3513,17,4F88DB66267A229
    OBEN_dbg_data_S,3515,3,C19A387F26F049D2
    LOTR_dbg_data_S,3516,10,5947707BC3E35D67
    ONCD_dbg_data_S,3517,2,BD8578330451B93
    SHIL_dbg_data_S,3518,9,61227955CF817EB8
    VEFO_dbg_data_S,3519,0,BE1AF38C9715D63
    ALCD_dbg_data_S,3521,0,D154BCE30EE715A
    DADI_dbg_errts_S,3523,0,2DCCFAA5A064BAB
    DRSM_dbg_data_S,3524,4,E5A9B2336A1D3FEF
    ROPL_dbg_data_S,3525,1,8A781DBB236BBB52
    HODL_dbg_data_S,3526,4,123C3240571F2C5E
    HODN_dbg_data_S,3527,2,4FCC1D27BD1B1756
    ADSM_20ms_runtime_info_S,3601,2,CB8A4F276DFB42A
    ADSM_40ms_runtime_info_S,3602,6,751A64E50635DE9
    CASP_ego_path_gen_S,3701,1,271B8D3F36732C52
    CASP_ego_lane_change_S,3702,0,EF6E8E46C74C66AC
    CASP_shil_status_S,3705,0,D8EC42F6B91883F4
    CASP_vehicle_following_info_S,3706,1,FD129C66021ED8B
    CASP_elmo_ref_polynomials_S,3707,1,E21242975437786
    CASP_acc_ego_model_info_S,3708,3,9CB2B3AACC575A0
    CASP_obstruction_info_S,3709,0,7A9EBA81C04A30EB
    CASP_road_event_list_S,3712,5,43BCC991C2F38839
    CASP_loct_info_S,3713,3,F7A6ACF87871EEBF
    CASP_acc_info_S,3716,3,3BDB35F438C6798A
    CASP_emergency_steering_profile_S,3717,2,333638D51304278
    CASP_driver_state_S,3718,0,164D410AFEF348B
    CASP_accf_inhibit_signals_S,3719,0,EFC35312452FADB
    CASP_planning_to_dmod_S,3720,1,84D71C41B6D9BD89
    CASP_slca_activation_data_S,3721,1,7866113DAEC25F4
    CASP_lane_change_plan_status_S,3722,4,4942E60E2FEBC6B
    CASP_collision_target_S,3723,4,BD7F525F308BB5DD
    CASP_lat_decel_request_S,3724,0,E11C7BC055C0977D
    CASP_vru_lane_info_S,3725,0,E42C442B11979DD
    CASP_road_angle_estimation_S,3727,0,19AF40A2D70FC15
    CASP_fcam_cnstr_area_S,3728,0,5088E8BE844893D
    CASP_crossing_target_S,3729,3,B45A6CF3AC98D95
    CASP_long_plan_status_S,3731,1,C058B4CF715FFBA5
    CASP_route_plan_status_S,3732,0,618F9B72A4D555F
    CASP_lane_objects_info_S,3733,1,24485BB98439655
    CASP_route_plan_S,3734,2,896D86995720AFD6
    CASP_drsm_driver_state_S,3735,2,5F38DA37091D19
    CASP_eshil_target_info_S,3736,0,571756F68B9BCC
    CASP_hands_off_info_S,3737,2,8561A8B66ED96C5
    CASP_lka_traject_plan_status_S,3738,0,7028832B178D37C
    CASP_lcs_traject_plan_status_S,3739,1,3234C5FEDC9618
    CASP_emer_func_plan_input_S,3740,0,87B25CD894C7ED92
** **********   End: Info to be compressed ******** */


/* SERL struct names and hashes as a list stored in the compressed form */
static const u8 serl_ads_compressed_hashes[] = { /* 2360 bytes (uncompressed 4914 bytes) */
     0x78, 0x9c, 0x75, 0x58, 0xcb, 0x72, 0xe3, 0x38, 0x12, 0xbc, 0xeb, 0x5b, 0x78, 0x20, 0xde, 0xc0,
     0x11, 0xcf, 0x9d, 0x89, 0x70, 0x8f, 0x7b, 0xed, 0xee, 0xb9, 0x32, 0x68, 0x89, 0xb2, 0x35, 0x23,
     0x89, 0x5e, 0x4a, 0xea, 0xdd, 0xde, 0xaf, 0xdf, 0x04, 0x1f, 0x22, 0x4d, 0xf7, 0x86, 0x23, 0x7c,
     0x71, 0x16, 0x08, 0x54, 0x55, 0x66, 0x65, 0xd9, 0x86, 0x67, 0x5f, 0xbd, 0xdc, 0x2e, 0xd5, 0xe1,
     0xfc, 0x7e, 0xbb, 0x56, 0xcf, 0x85, 0x2c, 0x49, 0x51, 0x16, 0x84, 0x53, 0x42, 0xa4, 0x97, 0x9a,
     0x1b, 0x65, 0x92, 0x26, 0x1b, 0x9b, 0x71, 0xc7, 0xf6, 0xfc, 0x7a, 0xb8, 0xde, 0x76, 0xd5, 0xb6,
     0x3d, 0x5f, 0xbb, 0xf6, 0xd8, 0xc3, 0x29, 0xe0, 0x41, 0x70, 0xe6, 0x29, 0x89, 0x8e, 0xfa, 0x28,
     0x4b, 0xae, 0x46, 0x78, 0x7d, 0xfd, 0x80, 0x64, 0x40, 0x0a, 0xa6, 0x4a, 0x49, 0x84, 0x56, 0x81,
     0x10, 0x46, 0x25, 0xdd, 0x78, 0xfb, 0xfc, 0xb5, 0xfa, 0xd1, 0xbc, 0x8d, 0x17, 0xb8, 0x1c, 0x5e,
     0xcf, 0xf5, 0xf1, 0xd2, 0xe3, 0x65, 0x41, 0x0a, 0x6f, 0x59, 0xa0, 0x49, 0x2b, 0x49, 0x11, 0x12,
     0xf9, 0x00, 0xdf, 0x75, 0x87, 0x1f, 0x4d, 0x57, 0xbd, 0x9d, 0x0e, 0x8b, 0x6b, 0xab, 0x82, 0xb2,
     0x22, 0x26, 0x2f, 0x58, 0x52, 0x46, 0x44, 0xaf, 0x5c, 0xbe, 0x77, 0x8f, 0x3f, 0xb6, 0xd7, 0xea,
     0xda, 0x76, 0xff, 0xba, 0x35, 0x0b, 0xbc, 0xc6, 0x6d, 0xa4, 0xb4, 0x8c, 0xaa, 0xa0, 0x8c, 0x21,
     0x82, 0x84, 0xe0, 0x66, 0xf8, 0xfe, 0x76, 0xa9, 0x17, 0x60, 0x83, 0xab, 0x48, 0x4a, 0x4a, 0x12,
     0x55, 0x64, 0x21, 0x2a, 0xa3, 0x8d, 0x18, 0xc0, 0xcd, 0x7f, 0xae, 0x55, 0xdd, 0xbc, 0x54, 0xcd,
     0x65, 0x91, 0x43, 0x42, 0x0b, 0x56, 0x18, 0x69, 0x83, 0x8d, 0xc4, 0x32, 0x6e, 0x98, 0x2b, 0xc5,
     0xf8, 0xd4, 0x7a, 0xbb, 0xdd, 0x57, 0xaf, 0xcd, 0xb9, 0xe9, 0x0e, 0xdb, 0x45, 0x80, 0x28, 0x64,
     0xa1, 0x2c, 0x33, 0x91, 0x08, 0x87, 0x6c, 0x6a, 0xc1, 0x7c, 0x1a, 0x02, 0x4e, 0x0d, 0xef, 0x3f,
     0xd2, 0xbe, 0xfc, 0xd5, 0x6c, 0xaf, 0x08, 0xd9, 0xb7, 0xd5, 0xf1, 0x70, 0x19, 0xc2, 0x24, 0xbe,
     0x43, 0xa5, 0x56, 0x5e, 0x0a, 0x1f, 0x89, 0xa7, 0xce, 0xb3, 0x39, 0x6a, 0xdb, 0x9e, 0x4e, 0xed,
     0x79, 0x88, 0xc8, 0x60, 0x85, 0x17, 0x73, 0x1b, 0x2d, 0x0e, 0x27, 0xa5, 0x62, 0x4e, 0xc8, 0xf1,
     0x0d, 0xb8, 0x4e, 0xb5, 0xfb, 0x79, 0xae, 0x4f, 0xb8, 0xd2, 0xf8, 0x99, 0xfb, 0x17, 0x74, 0x21,
     0x0a, 0xae, 0x5c, 0xe9, 0x39, 0x2f, 0x09, 0x49, 0x3a, 0x46, 0x26, 0xe7, 0xa8, 0x63, 0x7d, 0x6e,
     0xaa, 0x97, 0xf6, 0x76, 0xde, 0xd5, 0xdd, 0xa1, 0xe9, 0xcb, 0x46, 0x72, 0xae, 0x82, 0xd7, 0xda,
     0x79, 0x1b, 0x4d, 0xa4, 0x56, 0x6b, 0x1f, 0xc6, 0xc4, 0xd6, 0xeb, 0xc4, 0xd2, 0x12, 0x77, 0xd2,
     0x4a, 0xb0, 0x60, 0x54, 0x4c, 0x44, 0x3b, 0x22, 0xf8, 0x58, 0xe4, 0x7a, 0xf7, 0xd7, 0x70, 0xfc,
     0xf2, 0xe1, 0x39, 0x84, 0x16, 0xaa, 0x30, 0x82, 0x09, 0x1e, 0x35, 0x9e, 0xad, 0xa3, 0x96, 0x63,
     0x99, 0xaf, 0x5d, 0xbd, 0xdf, 0xe3, 0x09, 0xdd, 0xed, 0x38, 0x5c, 0x05, 0x0d, 0x81, 0x1f, 0x67,
     0x42, 0x10, 0x8e, 0x2a, 0xe2, 0x68, 0x0a, 0x74, 0x4e, 0xcf, 0xbe, 0x3e, 0x1c, 0x2f, 0xf5, 0xbe,
     0xe9, 0x91, 0x1c, 0xf7, 0xa0, 0x84, 0x5a, 0x6a, 0xa2, 0x76, 0x11, 0x5d, 0x1a, 0xa7, 0xf4, 0xd7,
     0xef, 0xd5, 0x5b, 0xdb, 0x1d, 0xfe, 0xbb, 0xc8, 0x24, 0x55, 0x48, 0x4a, 0x74, 0xbe, 0x44, 0x22,
     0xd1, 0x0a, 0x31, 0xa8, 0x31, 0x91, 0x78, 0x5c, 0xb3, 0xab, 0x2e, 0xef, 0x0d, 0x7e, 0x1f, 0x0f,
     0xa7, 0xc3, 0xe2, 0xd6, 0xb9, 0xdd, 0x52, 0x72, 0xda, 0xeb, 0x28, 0x83, 0xa1, 0xc9, 0x70, 0x52,
     0xce, 0x1d, 0xb4, 0x6d, 0x8f, 0xc8, 0xf8, 0x01, 0xdf, 0xb8, 0xd6, 0xdd, 0x6b, 0x73, 0x1d, 0xae,
     0xdf, 0x77, 0x9d, 0x73, 0x9e, 0x20, 0x2d, 0x56, 0x5a, 0x45, 0xf4, 0xb2, 0x29, 0xa6, 0xe7, 0x66,
     0xca, 0xdc, 0xeb, 0xc5, 0x72, 0x42, 0x93, 0xe3, 0xa5, 0x25, 0x26, 0x5a, 0xe7, 0x82, 0x17, 0x1f,
     0x93, 0x93, 0xd1, 0x97, 0x0a, 0x1f, 0x7a, 0xaf, 0xaf, 0x6f, 0x7d, 0x44, 0xe6, 0xbb, 0x37, 0x92,
     0x4b, 0xe9, 0x05, 0x21, 0x9e, 0x59, 0x3b, 0x86, 0xd4, 0xc8, 0x62, 0x6e, 0xeb, 0x7d, 0xd7, 0x34,
     0x33, 0x9c, 0xe2, 0x52, 0xcc, 0x1a, 0x65, 0x81, 0xc3, 0xcd, 0xa4, 0xb6, 0x4a, 0x8d, 0xb4, 0x3c,
     0x5d, 0x26, 0x6a, 0x5e, 0xae, 0xf5, 0xb5, 0x4f, 0x2c, 0xcb, 0xa4, 0xe7, 0x2e, 0x18, 0xbc, 0xdc,
     0x4a, 0xa3, 0xcb, 0xa0, 0xe9, 0x58, 0x83, 0x6b, 0x73, 0x7a, 0x6f, 0xba, 0xfa, 0x7a, 0xeb, 0x9a,
     0xea, 0xd2, 0x9c, 0x2f, 0x6d, 0x37, 0xf7, 0x05, 0xcb, 0xf5, 0x88, 0x29, 0x78, 0x1f, 0x51, 0x67,
     0x6b, 0x13, 0x9a, 0xd6, 0x4e, 0xec, 0xfc, 0x2c, 0x42, 0x1c, 0xc5, 0x2b, 0xb4, 0x49, 0x24, 0x94,
     0xd6, 0x81, 0x06, 0x02, 0xa2, 0x55, 0x7e, 0xe2, 0xfe, 0x32, 0xa0, 0x17, 0xb9, 0xd2, 0x04, 0x0a,
     0xea, 0x73, 0x4b, 0x51, 0x70, 0x3a, 0xf7, 0xe8, 0x12, 0x98, 0x9f, 0x1b, 0x4b, 0x2d, 0x52, 0xcc,
     0x8d, 0x8c, 0xe7, 0x3b, 0xbe, 0x52, 0x89, 0xf6, 0x76, 0x1d, 0x6f, 0xcd, 0x73, 0xbf, 0x71, 0x49,
     0xa3, 0x82, 0x54, 0xa0, 0xdf, 0x4a, 0xa2, 0x24, 0xbb, 0xd3, 0x7e, 0xec, 0x8b, 0x1d, 0x2a, 0x55,
     0x9f, 0xb7, 0xcd, 0xbd, 0x35, 0xb8, 0xc0, 0xe5, 0x93, 0x8c, 0x54, 0x97, 0x24, 0x99, 0xe8, 0x91,
     0x2a, 0x2a, 0x16, 0x51, 0x7d, 0x2a, 0xb3, 0xd6, 0x65, 0xac, 0xcc, 0xc5, 0x2a, 0xa5, 0xe7, 0x52,
     0x4b, 0x6d, 0x42, 0x24, 0x81, 0x2c, 0xb9, 0x75, 0xde, 0xf6, 0x28, 0x10, 0xa4, 0x90, 0x96, 0x52,
     0x85, 0xc3, 0x0c, 0xb8, 0x68, 0x9d, 0x20, 0x2b, 0x0a, 0x2e, 0x6e, 0xad, 0xfb, 0x12, 0x91, 0x52,
     0x08, 0xf0, 0x3b, 0x19, 0xa3, 0xa0, 0x8a, 0x03, 0xfa, 0xad, 0x45, 0x57, 0x0d, 0x17, 0x78, 0xa9,
     0x2f, 0x7d, 0x41, 0xb9, 0xc1, 0x1b, 0xa3, 0x41, 0x45, 0x19, 0x85, 0x8e, 0xf3, 0x32, 0x44, 0xcd,
     0x7f, 0x21, 0x6d, 0xc3, 0xf9, 0x7d, 0x1f, 0x0b, 0xa4, 0xba, 0xa0, 0xce, 0x48, 0x1d, 0x48, 0xb4,
     0xdc, 0xa4, 0x34, 0x96, 0xb2, 0x39, 0xa1, 0x55, 0xfa, 0x4b, 0xe7, 0x6f, 0x60, 0x08, 0x8d, 0xaf,
     0x14, 0x59, 0x3e, 0x43, 0xca, 0x33, 0x02, 0x7c, 0xf4, 0x94, 0x2b, 0x2d, 0xc6, 0x1e, 0xeb, 0xda,
     0x1a, 0xd4, 0xca, 0xbf, 0x9a, 0xcb, 0xf5, 0x70, 0xaa, 0xaf, 0x99, 0x33, 0x39, 0x84, 0xe1, 0x1b,
     0xa8, 0x3a, 0x4f, 0x8e, 0x79, 0x74, 0xb3, 0x48, 0x62, 0x7a, 0x44, 0x6e, 0xe1, 0x77, 0x28, 0xc9,
     0xf9, 0x70, 0x7e, 0x9d, 0x3e, 0x94, 0x23, 0x78, 0x16, 0x07, 0x9e, 0x98, 0xa5, 0x5a, 0x83, 0x90,
     0x9a, 0x13, 0x36, 0xe7, 0x68, 0x81, 0x13, 0x99, 0x85, 0xd1, 0xa0, 0x36, 0x4a, 0x24, 0x6a, 0x18,
     0xb3, 0x71, 0xec, 0xf7, 0x9f, 0xe7, 0x2c, 0x4e, 0x55, 0x73, 0xc6, 0x83, 0xdf, 0x4e, 0xcd, 0x79,
     0x96, 0x4d, 0x21, 0x51, 0x01, 0x1e, 0x99, 0xe2, 0xc1, 0x06, 0x06, 0x85, 0xe2, 0x54, 0xce, 0xed,
     0xbb, 0x24, 0xb9, 0xc0, 0xdc, 0x42, 0x76, 0x98, 0xd6, 0x12, 0xa2, 0x13, 0x92, 0x2f, 0xd1, 0xbf,
     0x93, 0x5e, 0x6e, 0x2f, 0x48, 0xea, 0xf5, 0xf0, 0x63, 0x78, 0xe6, 0xae, 0xbe, 0xd6, 0x7d, 0x48,
     0xd6, 0x05, 0x0e, 0x46, 0x28, 0xae, 0x4b, 0x24, 0xa9, 0x94, 0x69, 0x9a, 0x2e, 0xcd, 0xf1, 0xef,
     0x5f, 0x45, 0x48, 0x0c, 0x5e, 0xe8, 0x49, 0x62, 0x50, 0x5a, 0x50, 0xca, 0x43, 0xe2, 0xc8, 0x58,
     0x83, 0x71, 0x48, 0xe0, 0xcd, 0xe0, 0xe2, 0x31, 0x07, 0xcf, 0x51, 0x24, 0x37, 0x26, 0x63, 0xce,
     0x2a, 0x9a, 0xa2, 0x74, 0xcc, 0x68, 0x5b, 0x2e, 0xca, 0x70, 0x6a, 0x77, 0x4d, 0x4f, 0x12, 0x09,
     0x92, 0xf4, 0xd9, 0x17, 0x9a, 0xc6, 0x92, 0x27, 0x0f, 0xbd, 0x25, 0x66, 0xf1, 0xde, 0x7b, 0xfa,
     0x33, 0x18, 0x95, 0x32, 0x85, 0x76, 0x8e, 0x25, 0x43, 0x59, 0xb0, 0xca, 0x0b, 0x33, 0x49, 0xe1,
     0x74, 0x8b, 0x0f, 0x78, 0x5e, 0x70, 0x74, 0x0f, 0xe4, 0x2f, 0x09, 0xc4, 0x24, 0xe4, 0xc9, 0x8c,
     0x67, 0x5f, 0x8e, 0xdb, 0xba, 0xef, 0x99, 0xb9, 0x99, 0x65, 0xae, 0x96, 0xa7, 0xd4, 0xaa, 0x90,
     0xb8, 0x4a, 0xa0, 0x42, 0x1c, 0x3b, 0xa7, 0x3d, 0xe3, 0xa9, 0xf9, 0x4c, 0x98, 0x8d, 0xc3, 0x36,
     0x4f, 0x88, 0x89, 0x80, 0x52, 0xe2, 0x9d, 0x50, 0xb2, 0x54, 0xf2, 0xa0, 0x5c, 0x54, 0x3a, 0x24,
     0xba, 0x79, 0x7a, 0xfc, 0xf2, 0x58, 0xed, 0x5e, 0x5e, 0xa7, 0x6c, 0x30, 0x01, 0x63, 0x84, 0xb9,
     0x1e, 0xa9, 0xd7, 0x04, 0x21, 0xba, 0x74, 0x8a, 0x42, 0x16, 0x36, 0x31, 0x7d, 0x7f, 0x58, 0x01,
     0x73, 0xfb, 0x2a, 0x66, 0x31, 0x93, 0x95, 0x77, 0xaa, 0xf4, 0x5a, 0xc6, 0x8d, 0x7d, 0x48, 0xdf,
     0x57, 0x30, 0x24, 0x02, 0xc4, 0x13, 0x91, 0xc6, 0x64, 0x4b, 0x61, 0xa8, 0x76, 0x8a, 0x6f, 0xac,
     0xf7, 0x69, 0x85, 0xcb, 0x09, 0x88, 0x3e, 0x11, 0xc7, 0x13, 0x4e, 0xf5, 0x2e, 0xd8, 0xb4, 0x79,
     0x7a, 0x88, 0xcf, 0x2b, 0x98, 0x00, 0x8d, 0x5d, 0x89, 0x3f, 0x26, 0xee, 0x95, 0xe5, 0x94, 0x91,
     0x4d, 0xfc, 0xc7, 0xd7, 0xa7, 0x15, 0x2a, 0x0b, 0x08, 0x37, 0xc1, 0x58, 0x28, 0x1e, 0x4e, 0x22,
     0x46, 0xfb, 0xcd, 0xc3, 0xe3, 0xb7, 0x7f, 0xae, 0x60, 0x0a, 0x69, 0x24, 0xda, 0x60, 0xe4, 0x68,
     0x4d, 0x6c, 0x88, 0x18, 0x13, 0x62, 0x93, 0xbe, 0x3f, 0xdb, 0x15, 0x4e, 0x67, 0x6a, 0x07, 0xce,
     0x1d, 0xe7, 0x10, 0x5d, 0x30, 0x95, 0xba, 0xcd, 0x83, 0xf5, 0xdf, 0x56, 0x30, 0x90, 0xa1, 0x30,
     0xd4, 0x32, 0x62, 0x5d, 0x62, 0xda, 0x31, 0x3d, 0x7c, 0x76, 0x8d, 0x23, 0xd9, 0x79, 0x16, 0x30,
     0x41, 0x46, 0x38, 0x20, 0x30, 0xc0, 0x19, 0x41, 0xb1, 0xe3, 0xf3, 0xd7, 0x55, 0x8a, 0x49, 0x6e,
     0xcd, 0x28, 0x7d, 0x74, 0xb0, 0x57, 0x44, 0x0b, 0x38, 0x14, 0x28, 0xed, 0x83, 0xb5, 0x5f, 0x57,
     0x38, 0x9a, 0x0f, 0x24, 0x01, 0xb2, 0x03, 0x2a, 0x52, 0x57, 0x42, 0xef, 0xd3, 0xe6, 0xdb, 0x93,
     0xf5, 0x2b, 0x1c, 0x6a, 0xa1, 0x0a, 0x9e, 0xb4, 0x0e, 0x0e, 0xed, 0x2c, 0x15, 0xc4, 0xd3, 0x6c,
     0x1e, 0x5d, 0xfc, 0x63, 0x85, 0x13, 0x28, 0xad, 0x27, 0xc8, 0x9e, 0x56, 0x89, 0xe6, 0x8e, 0xc1,
     0x08, 0xc9, 0xf9, 0x5b, 0xa5, 0x19, 0xc6, 0x0c, 0x6f, 0x11, 0x86, 0x2b, 0x55, 0x2a, 0x98, 0xb2,
     0xc8, 0x44, 0x90, 0x6a, 0xf3, 0xf8, 0x87, 0x0f, 0x2b, 0x20, 0xe8, 0x5f, 0xb8, 0x00, 0x2e, 0x6b,
     0xc6, 0x4a, 0x2e, 0x88, 0x33, 0x6c, 0xf3, 0xfc, 0xdb, 0xef, 0xeb, 0xf7, 0xea, 0xac, 0xe8, 0x04,
     0x8a, 0x6e, 0x84, 0xf0, 0x30, 0xb6, 0x2a, 0x3a, 0xbd, 0xf9, 0x33, 0xa6, 0x55, 0x8f, 0x82, 0x59,
     0x68, 0x02, 0x90, 0x1b, 0x59, 0xf6, 0xa8, 0x1e, 0xbe, 0xca, 0xd0, 0x7a, 0xeb, 0xaf, 0xd2, 0x3c,
     0xfe, 0x02, 0xbc, 0x96, 0xf3, 0x91, 0x95, 0x31, 0x02, 0x68, 0x37, 0x50, 0xaa, 0xdf, 0x7b, 0x58,
     0xd3, 0x75, 0xbd, 0x36, 0x01, 0x97, 0xa7, 0x37, 0xc5, 0x14, 0x4e, 0x18, 0xf6, 0xb6, 0x94, 0xdc,
     0x59, 0xb7, 0x09, 0x4f, 0xcf, 0x5f, 0x56, 0xc7, 0xf5, 0x1d, 0x2a, 0xac, 0x71, 0x28, 0x98, 0xb4,
     0x24, 0xb0, 0x04, 0xfb, 0xf4, 0xf4, 0xb8, 0xae, 0x1a, 0xcd, 0xe4, 0x84, 0x5f, 0xd0, 0x24, 0x38,
     0x40, 0x61, 0x6d, 0x1c, 0x84, 0xeb, 0xb7, 0xc7, 0xb0, 0xc6, 0x49, 0x9c, 0x47, 0x28, 0xf3, 0x8c,
     0xf2, 0x52, 0x28, 0x92, 0xa8, 0x17, 0x31, 0xe3, 0x56, 0xd5, 0xa0, 0x39, 0x79, 0x90, 0x1b, 0x4f,
     0x02, 0x55, 0x2e, 0xc0, 0x26, 0x29, 0x21, 0xf3, 0xee, 0xf1, 0xa5, 0xa2, 0x25, 0xcc, 0x48, 0x77,
     0x3b, 0x63, 0x46, 0xdc, 0x27, 0x2d, 0xcb, 0xbb, 0x0d, 0x2d, 0xbc, 0xd3, 0x96, 0x27, 0xaa, 0x64,
     0x80, 0x4f, 0xa2, 0x76, 0xc0, 0xf3, 0x5f, 0xe3, 0x69, 0xb6, 0xe5, 0x82, 0x58, 0xc9, 0x23, 0xa8,
     0x83, 0x22, 0xc6, 0x51, 0x7a, 0x9a, 0xd7, 0x76, 0xb0, 0x44, 0xd9, 0x05, 0x03, 0xaa, 0xb2, 0x3a,
     0x14, 0xd9, 0x64, 0x6a, 0xbc, 0x9e, 0x49, 0xc5, 0x70, 0x67, 0x3a, 0x63, 0x7b, 0x27, 0xbb, 0x7d,
     0xab, 0xcf, 0xaf, 0xcd, 0x00, 0xa7, 0xbd, 0xc1, 0x91, 0x51, 0x47, 0x2e, 0xbd, 0xe2, 0x1e, 0xab,
     0x88, 0x1f, 0x55, 0xed, 0xed, 0x70, 0x9c, 0xe7, 0x0f, 0xa0, 0x99, 0xd8, 0x41, 0x47, 0xcf, 0x69,
     0x92, 0xce, 0x80, 0x91, 0x2c, 0xf1, 0xfb, 0xde, 0x94, 0xa5, 0xac, 0xda, 0xc3, 0x3e, 0xb6, 0xff,
     0xce, 0xe2, 0x36, 0x5d, 0x5d, 0xf5, 0xdb, 0x53, 0x0a, 0x18, 0xa0, 0x38, 0xba, 0xc4, 0x6e, 0x16,
     0xb4, 0x9b, 0x66, 0xc4, 0xa9, 0xad, 0xba, 0x66, 0x5f, 0xbd, 0xb7, 0xc7, 0x9f, 0x67, 0x68, 0xe2,
     0xb0, 0x6f, 0x21, 0x24, 0x93, 0x3e, 0xc2, 0x05, 0x73, 0x8a, 0x51, 0xc7, 0x99, 0x52, 0x5a, 0xce,
     0x3e, 0x24, 0xbf, 0x62, 0x50, 0xfc, 0xf9, 0x1b, 0x3a, 0xaf, 0x39, 0xde, 0x51, 0x07, 0xd3, 0xe8,
     0xbd, 0x50, 0x62, 0x9a, 0x0f, 0xed, 0xcb, 0xe5, 0xda, 0xdd, 0xb6, 0xfd, 0x10, 0x9a, 0xe1, 0xb9,
     0x39, 0x95, 0x35, 0x20, 0xad, 0x26, 0xbe, 0xe4, 0x16, 0xad, 0xe7, 0x16, 0xf3, 0xa4, 0xf9, 0xb1,
     0x18, 0xa1, 0x4c, 0x81, 0xbb, 0x58, 0x3d, 0x98, 0xc3, 0x38, 0x37, 0x98, 0x89, 0xe8, 0x68, 0xcd,
     0xee, 0x43, 0x65, 0x5e, 0x08, 0x00, 0xcc, 0xb6, 0x2b, 0x29, 0x38, 0x64, 0x30, 0x43, 0x69, 0x45,
     0x62, 0x74, 0x69, 0xbe, 0xf8, 0x8c, 0x93, 0xfd, 0x3a, 0x10, 0x1c, 0x13, 0x89, 0x83, 0x1f, 0x12,
     0xde, 0x7d, 0xe1, 0x44, 0x50, 0xc9, 0xed, 0x4f, 0x24, 0xbe, 0x81, 0x7f, 0xc9, 0x33, 0xab, 0x6b,
     0xf7, 0x87, 0xe3, 0x50, 0xad, 0x9e, 0xa5, 0x0c, 0xbd, 0xcd, 0x74, 0x80, 0x56, 0x94, 0x9c, 0x2a,
     0xfd, 0x61, 0x15, 0x9d, 0xfc, 0x2e, 0xa0, 0xd9, 0x4d, 0x11, 0xc9, 0x03, 0xfc, 0xbd, 0x05, 0x0d,
     0x18, 0x9f, 0xf2, 0xde, 0xdb, 0xa3, 0xc3, 0xf9, 0xed, 0xf0, 0x72, 0x58, 0xee, 0xb9, 0x08, 0x31,
     0x7d, 0x2f, 0x78, 0x86, 0x75, 0x82, 0x72, 0x41, 0x93, 0x9d, 0x36, 0xd1, 0xfb, 0x1c, 0xbc, 0xb6,
     0x70, 0xd7, 0xed, 0xae, 0x87, 0xd3, 0x6c, 0xa7, 0x34, 0x46, 0x15, 0xf1, 0x1c, 0x53, 0x0b, 0xd6,
     0x3a, 0xe8, 0xe5, 0x40, 0xfc, 0x3c, 0xff, 0x11, 0x93, 0xbb, 0x13, 0xe5, 0x94, 0xd8, 0xba, 0xb1,
     0x94, 0xc2, 0x21, 0x4f, 0x2d, 0xb4, 0x6c, 0xcc, 0xfc, 0xb9, 0x65, 0xe7, 0x61, 0xd5, 0x02, 0xb3,
     0x0d, 0xa7, 0x58, 0xea, 0x23, 0x2c, 0x80, 0xf3, 0xd2, 0x4d, 0xae, 0xe1, 0xe3, 0xbe, 0x32, 0xc0,
     0x61, 0x7e, 0xa1, 0x65, 0x98, 0xd3, 0x38, 0x9e, 0x95, 0x18, 0xf1, 0x22, 0x2c, 0x36, 0xbf, 0x5d,
     0xb3, 0x45, 0xf3, 0x74, 0x0d, 0xac, 0xf8, 0x58, 0xe1, 0x7e, 0xeb, 0x8a, 0xd8, 0x39, 0x54, 0xde,
     0xa5, 0x84, 0x2f, 0x8d, 0x52, 0x63, 0xc0, 0x8f, 0xee, 0x36, 0x5c, 0xed, 0x5e, 0x3d, 0x9a, 0x69,
     0x10, 0x39, 0xc5, 0x22, 0x4a, 0x1d, 0x21, 0x46, 0x99, 0xe9, 0xf0, 0xbe, 0x79, 0xf0, 0x00, 0x14,
     0xeb, 0x83, 0x29, 0x44, 0x4c, 0x5e, 0x79, 0xa1, 0xd6, 0x09, 0xfb, 0x10, 0x0d, 0xaa, 0x4c, 0x9e,
     0x4c, 0x9b, 0xda, 0xb6, 0x3e, 0x55, 0xdb, 0x33, 0xba, 0xb4, 0xaa, 0xbb, 0x66, 0x4c, 0x52, 0x2e,
     0x1d, 0x46, 0x9a, 0xce, 0x2b, 0xa0, 0xe6, 0x5c, 0x1b, 0x36, 0x7e, 0x61, 0xdb, 0xb5, 0x97, 0xcb,
     0xe1, 0x6e, 0xdc, 0x06, 0x74, 0x36, 0xc2, 0x8e, 0x63, 0x31, 0xf3, 0xf0, 0x90, 0xde, 0xe8, 0x30,
     0xfd, 0x4b, 0xe0, 0x6e, 0x79, 0x96, 0xb9, 0x64, 0xb9, 0x02, 0x78, 0xa5, 0x76, 0xdc, 0x27, 0xe8,
     0x2d, 0x76, 0xc1, 0x69, 0xcf, 0xea, 0x60, 0x5f, 0x3e, 0x27, 0x9f, 0x65, 0x85, 0xc0, 0xfe, 0x9d,
     0x0c, 0x8c, 0x86, 0xe5, 0x41, 0x08, 0x91, 0x16, 0x25, 0x1b, 0xb6, 0xe2, 0xcb, 0x9c, 0x1f, 0x96,
     0x1d, 0x30, 0xc5, 0xad, 0x85, 0xc3, 0xec, 0xe4, 0x0c, 0x1e, 0xf8, 0xf3, 0xf9, 0x3d, 0x90, 0xf7,
     0xcb, 0x92, 0x0c, 0x5a, 0x1a, 0x23, 0xd0, 0x4e, 0x36, 0x05, 0x39, 0x75, 0xf3, 0xe5, 0xf4, 0xb9,
     0xa5, 0x59, 0x5e, 0x50, 0x50, 0x51, 0x1d, 0x6c, 0x26, 0x31, 0x56, 0x8e, 0x49, 0x04, 0x7b, 0xa9,
     0x1a, 0x73, 0x32, 0x5f, 0x24, 0x5b, 0x0c, 0xa8, 0x36, 0xb4, 0x38, 0x49, 0xed, 0x0c, 0x08, 0x3c,
     0x6e, 0x13, 0xf5, 0x79, 0x87, 0xd5, 0x73, 0xbf, 0x5f, 0x60, 0x33, 0xb1, 0xb4, 0x90, 0xc4, 0x6a,
     0xcc, 0xdd, 0x18, 0x8c, 0x9c, 0xf6, 0xd5, 0xe3, 0xdf, 0x75, 0xde, 0x59, 0xfb, 0xd5, 0xff, 0x53,
     0x6a, 0x72, 0xa1, 0x20, 0xa1, 0x10, 0x04, 0xb4, 0x02, 0xfc, 0x1a, 0x53, 0x7e, 0x76, 0xcc, 0xff,
     0x37, 0x2a, 0xdb, 0x66, 0x46, 0x19, 0xf7, 0x58, 0xe6, 0x02, 0x76, 0x04, 0xa2, 0xd7, 0x6b, 0x48,
     0x1f, 0x32, 0x2d, 0xa1, 0x30, 0xef, 0xc3, 0x7f, 0x27, 0x1c, 0x15, 0x1e, 0x14, 0x83, 0xab, 0xc2,
     0x05, 0xe9, 0xff, 0x00, 0xd7, 0x90, 0x91, 0xe7};




/* Source: XDAPM_SendAdscBusInput */
/* ADSC_bus_input_S,601,0,142116C684979F81 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ADSC_BUS_INPUT_S                       = {   601,   0 };

/* Source: XDAPM_SendAdscLongCtrlData */
/* ADSC_longitud_control_S,602,0,D543C21EB2CE6047 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ADSC_LONGITUD_CONTROL_S                = {   602,   0 };

/* Source: XDAPM_SendAdscLatCtrlData */
/* ADSC_lat_control_S,603,0,537061587D113262 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ADSC_LAT_CONTROL_S                     = {   603,   0 };

/* Source: XADSM_Get_VehInputSignals */
/* CASP_veh_input_signals_S,606,1,CA3D2F876287DE4 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_VEH_INPUT_SIGNALS_S               = {   606,   1 };

/* Source: XADSM_Get_DriverHmiInput */
/* CASP_driver_hmi_input_S,607,23,EFC53F795EC7BF81 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_DRIVER_HMI_INPUT_S                = {   607,  23 };

/* Source: XADSM_Get_LotTorqueInput */
/* CASP_lot_torque_input_S,608,0,66A327D799151DDB */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LOT_TORQUE_INPUT_S                = {   608,   0 };

/* Source: XADSM_Get_LotFusaInput */
/* CASP_lot_fusa_input_S,609,1,62101E7E3DE79895 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LOT_FUSA_INPUT_S                  = {   609,   1 };

/* Source: XADSM_Get_ExtAebEssInput */
/* CASP_ext_aeb_ess_input_S,612,3,96ADAE1A3493B052 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EXT_AEB_ESS_INPUT_S               = {   612,   3 };

/* Source: XDAPM_Get_AccfGenericInput */
/* CASP_accf_generic_input_S,615,6,7A39E15BD54853CF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACCF_GENERIC_INPUT_S              = {   615,   6 };

/* Source: XADSM_Get_ME4ExtObjectInfoList */
/* CASP_me4_ext_object_info_list_S,616,3,2687C65CE1C2BC3 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ME4_EXT_OBJECT_INFO_LIST_S        = {   616,   3 };

/* Source: XADSM_Get_ME4CommonInfo */
/* CASP_me4_common_info_S,617,0,4AEA8531073B565 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ME4_COMMON_INFO_S                 = {   617,   0 };

/* Source: XADSM_OBJD_OBJECTS_INPUT */
/* CASP_gen_dynamic_object_list_S,618,5,47B0C44011F8EE36 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_GEN_DYNAMIC_OBJECT_LIST_S         = {   618,   5 };

/* Source: XADSM_OBJD_LANES_INPUT */
/* CASP_gen_lane_boundaries_S,619,1,DC88BCAE9E2A88CD */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_GEN_LANE_BOUNDARIES_S             = {   619,   1 };

/* Source: XADSM_Get_LatFusaInput */
/* CASP_lat_fusa_input_S,620,0,8753D97EF18B1544 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_FUSA_INPUT_S                  = {   620,   0 };

/* Source: XADSM_Get_AdjLaneObjectInfo */
/* CASP_adj_lane_object_info_S,622,7,95354E8C658E861 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ADJ_LANE_OBJECT_INFO_S            = {   622,   7 };

/* Source: XADSM_Get_TrafficRules */
/* CASP_traffic_rules_S,623,3,3B9DD5B271B2FD2 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_TRAFFIC_RULES_S                   = {   623,   3 };

/* Source: XADSM_Get_ME4FailSafe */
/* CASP_me4_failsafe_S,624,0,212A29E8BE537EF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ME4_FAILSAFE_S                    = {   624,   0 };

/* Source: XADSM_Get_MapHorizonInfo */
/* CASP_map_horizon_info_S,627,5,EBC0531798ED75 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_MAP_HORIZON_INFO_S                = {   627,   5 };

/* Source: XADSM_Get_FusedSpeedLimitInfo */
/* CASP_fused_speed_limit_info_S,628,0,FFB8C8E6D92F9410 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_FUSED_SPEED_LIMIT_INFO_S          = {   628,   0 };

/* Source: CAFC_GetCollisionTargetList */
/* CASP_ext_collision_targets_S,629,1,6BBC1B15A6A718CF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EXT_COLLISION_TARGETS_S           = {   629,   1 };

/* Source: XADSM_Get_ME4TrafficSignList */
/* CASP_me4_traffic_sign_list_S,630,0,FB40A19EABBDC5 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ME4_TRAFFIC_SIGN_LIST_S           = {   630,   0 };

/* Source: XADSM_Get_TrafficSignsOnPath */
/* CASP_traffic_signs_on_path_S,631,0,C96466C511C3AA5 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_TRAFFIC_SIGNS_ON_PATH_S           = {   631,   0 };

/* Source: XADSM_Get_AesEssFreePath */
/* CASP_aes_ess_free_path_S,632,1,3A97AAA5C1B68A77 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_AES_ESS_FREE_PATH_S               = {   632,   1 };

/* Source: XADSM_Get_DmsDriverState */
/* CASP_dms_driver_state_S,633,0,4BD9B8CA6980D822 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_DMS_DRIVER_STATE_S                = {   633,   0 };

/* Source: XADSM_Get_AirTemperature */
/* CASP_temperature_sensor_input_S,634,0,EFDCCE54EAAFA85A */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_TEMPERATURE_SENSOR_INPUT_S        = {   634,   0 };

/* Source: XADSM_Output_LongitudControl */
/* CASP_longitud_control_S,640,2,89F1D0AB1C2579F0 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LONGITUD_CONTROL_S                = {   640,   2 };

/* Source: XADSM_Output_LotTorqueControl */
/* CASP_lot_torque_control_S,641,0,109D29914A25372 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LOT_TORQUE_CONTROL_S              = {   641,   0 };

/* Source: XADSM_Output_LatControl */
/* CASP_lat_control_S,642,1,E085FEA88C632B4 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_CONTROL_S                     = {   642,   1 };

/* Source: XADSM_Output_LotFusaOutput */
/* CASP_lot_fusa_output_S,643,3,462E721071B01763 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LOT_FUSA_OUTPUT_S                 = {   643,   3 };

/* Source: XADSM_Output_AccSpeedDistanceInfo */
/* CASP_acc_speed_distance_info_S,645,2,F6E2801F9EC9B825 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACC_SPEED_DISTANCE_INFO_S         = {   645,   2 };

/* Source: XADSM_Output_AccStateHmi */
/* CASP_acc_state_hmi_S,646,0,C06C468689DE1D1 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACC_STATE_HMI_S                   = {   646,   0 };

/* Source: XADSM_Output_LatFunc */
/* CASP_lat_func_S,647,9,6A227C9B9DC8AB51 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_FUNC_S                        = {   647,   9 };

/* Source: XADSM_Output_LatFusaOutput */
/* CASP_lat_fusa_output_S,648,0,4B10551F8F9976A3 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_FUSA_OUTPUT_S                 = {   648,   0 };

/* Source: XADSM_Output_HostStateBase */
/* CASP_host_state_base_S,649,3,E9BD93215840DE84 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_HOST_STATE_BASE_S                 = {   649,   3 };

/* Source: XADSM_Output_AccGenericOutputs */
/* CASP_accf_generic_outputs_S,650,1,2B968D1EA49FFA */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACCF_GENERIC_OUTPUTS_S            = {   650,   1 };

/* Source: XADSM_Output_EmergencyFunctionStatus */
/* CASP_emer_func_status_hmi_S,652,3,DF7D1129EC247857 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EMER_FUNC_STATUS_HMI_S            = {   652,   3 };

/* Source: XADSM_Output_RoadLoadEstimation */
/* CASP_road_load_estimation_S,653,1,79F4FB3CC965F5A3 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROAD_LOAD_ESTIMATION_S            = {   653,   1 };

/* Source: XADSM_Output_EssPlanningState */
/* CASP_ess_planning_status_S,654,3,34F3A28892F8413 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ESS_PLANNING_STATUS_S             = {   654,   3 };

/* Source: XADSM_Output_LatStatus */
/* CASP_lat_status_S,655,1,6E91F975F2933AE */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_STATUS_S                      = {   655,   1 };

/* Source: XADSM_Output_DynObjEnrichmentList */
/* CASP_dyn_obj_enrichment_list_S,656,9,4E374DAD3861426 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_DYN_OBJ_ENRICHMENT_LIST_S         = {   656,   9 };

/* Source: XADSM_Output_LongTargets */
/* CASP_long_targets_S,657,21,2388637EDFC01C2D */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LONG_TARGETS_S                    = {   657,  21 };

/* Source: XADSM_Output_LcsActivationData */
/* CASP_lcs_activation_data_S,659,1,4A8574807D106F52 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LCS_ACTIVATION_DATA_S             = {   659,   1 };

/* Source: XADSM_Output_ElkActivationData */
/* CASP_elk_activation_data_S,660,5,62F3753CCEC8BE1A */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ELK_ACTIVATION_DATA_S             = {   660,   5 };

/* Source: XADSM_Output_CommonLateralActData */
/* CASP_common_lateral_act_data_S,661,2,F33BA72FE6B398A0 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_COMMON_LATERAL_ACT_DATA_S         = {   661,   2 };

/* Source: XADSM_Output_RoadModel */
/* CASP_road_model_S,662,11,79F582E04FCD5B19 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROAD_MODEL_S                      = {   662,  11 };

/* Source: XADSM_Output_LongPlanning */
/* CASP_long_planning_S,663,19,8BB3F923DA7C5910 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LONG_PLANNING_S                   = {   663,  19 };

/* Source: XADSM_Output_LateralPlanning */
/* CASP_lateral_planning_S,664,4,2B6A7F5B3FF86399 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LATERAL_PLANNING_S                = {   664,   4 };

/* Source: XADSM_Output_LatFusaOutput */
/* CASP_slca_hmi_output_S,665,1,C22A7DF47F647E7 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_SLCA_HMI_OUTPUT_S                 = {   665,   1 };

/* Source: XADSM_Output_OncomingVehiclesInfo */
/* CASP_oncoming_vehicles_info_S,666,2,1B6F04D7BE78DF2 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ONCOMING_VEHICLES_INFO_S          = {   666,   2 };

/* Source: XADSM_OutputDebugData */
/* ROMO_dbg_data_S,3501,12,E2C8166680B7285F */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ROMO_DBG_DATA_S                        = {  3501,  12 };

/* Source: XADSM_OutputDebugData */
/* EFUL_dbg_data_S,3502,3,73A65C7CB70C86E */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_EFUL_DBG_DATA_S                        = {  3502,   3 };

/* Source: XADSM_OutputDebugData */
/* ALFU_dbg_data_S,3503,10,45E2EFA05928B74 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ALFU_DBG_DATA_S                        = {  3503,  10 };

/* Source: XADSM_OutputDebugData */
/* ACCF_dbg_data_S,3504,4,ECF1B4F73ACBDAF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ACCF_DBG_DATA_S                        = {  3504,   4 };

/* Source: XADSM_OutputDebugData */
/* RLES_dbg_data_S,3505,0,B0DAFF4C7A4231 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_RLES_DBG_DATA_S                        = {  3505,   0 };

/* Source: XADSM_OutputDebugData */
/* EGPR_dbg_data_S,3506,0,49D9A372BDA198C */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_EGPR_DBG_DATA_S                        = {  3506,   0 };

/* Source: XADSM_OutputDebugData */
/* LOTQ_dbg_data_S,3507,1,189718881ADE6315 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_LOTQ_DBG_DATA_S                        = {  3507,   1 };

/* Source: XADSM_OutputDebugData */
/* FUSA_dbg_data_S,3508,1,2D44B445792472B */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_FUSA_DBG_DATA_S                        = {  3508,   1 };

/* Source: XADSM_OutputDebugData */
/* LACT_dbg_data_S,3509,4,92A31ABF38B3898C */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_LACT_DBG_DATA_S                        = {  3509,   4 };

/* Source: XADSM_OutputDebugData */
/* LOCT_dbg_data_S,3510,14,9E195B98C6233199 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_LOCT_DBG_DATA_S                        = {  3510,  14 };

/* Source: XADSM_OutputDebugData */
/* ESPL_dbg_data_S,3511,2,E6CEBA3418547B63 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ESPL_DBG_DATA_S                        = {  3511,   2 };

/* Source: XADSM_OutputDebugData */
/* LAAP_dbg_data_S,3512,14,1DEA474D2B0299F */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_LAAP_DBG_DATA_S                        = {  3512,  14 };

/* Source: XADSM_OutputDebugData */
/* TRAC_dbg_data_S,3513,17,4F88DB66267A229 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_TRAC_DBG_DATA_S                        = {  3513,  17 };

/* Source: XADSM_OutputDebugData */
/* OBEN_dbg_data_S,3515,3,C19A387F26F049D2 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_OBEN_DBG_DATA_S                        = {  3515,   3 };

/* Source: XADSM_OutputDebugData */
/* LOTR_dbg_data_S,3516,10,5947707BC3E35D67 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_LOTR_DBG_DATA_S                        = {  3516,  10 };

/* Source: XADSM_OutputDebugData */
/* ONCD_dbg_data_S,3517,2,BD8578330451B93 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ONCD_DBG_DATA_S                        = {  3517,   2 };

/* Source: XADSM_OutputDebugData */
/* SHIL_dbg_data_S,3518,9,61227955CF817EB8 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_SHIL_DBG_DATA_S                        = {  3518,   9 };

/* Source: XADSM_OutputDebugData */
/* VEFO_dbg_data_S,3519,0,BE1AF38C9715D63 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_VEFO_DBG_DATA_S                        = {  3519,   0 };

/* Source: XADSM_OutputDebugData */
/* ALCD_dbg_data_S,3521,0,D154BCE30EE715A */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ALCD_DBG_DATA_S                        = {  3521,   0 };

/* Source: XADSM_OutputDebugData */
/* DADI_dbg_errts_S,3523,0,2DCCFAA5A064BAB */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_DADI_DBG_ERRTS_S                       = {  3523,   0 };

/* Source: XADSM_OutputDebugData */
/* DRSM_dbg_data_S,3524,4,E5A9B2336A1D3FEF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_DRSM_DBG_DATA_S                        = {  3524,   4 };

/* Source: XADSM_OutputDebugData */
/* ROPL_dbg_data_S,3525,1,8A781DBB236BBB52 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ROPL_DBG_DATA_S                        = {  3525,   1 };

/* Source: XADSM_OutputDebugData */
/* HODL_dbg_data_S,3526,4,123C3240571F2C5E */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_HODL_DBG_DATA_S                        = {  3526,   4 };

/* Source: XADSM_OutputDebugData */
/* HODN_dbg_data_S,3527,2,4FCC1D27BD1B1756 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_HODN_DBG_DATA_S                        = {  3527,   2 };

/* Source: XDADI_DbgTimeInfo */
/* ADSM_20ms_runtime_info_S,3601,2,CB8A4F276DFB42A */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ADSM_20MS_RUNTIME_INFO_S               = {  3601,   2 };

/* Source: XDADI_DbgTimeInfo */
/* ADSM_40ms_runtime_info_S,3602,6,751A64E50635DE9 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_ADSM_40MS_RUNTIME_INFO_S               = {  3602,   6 };

/* Source: XDADI_AllDataOutput */
/* CASP_ego_path_gen_S,3701,1,271B8D3F36732C52 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EGO_PATH_GEN_S                    = {  3701,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_ego_lane_change_S,3702,0,EF6E8E46C74C66AC */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EGO_LANE_CHANGE_S                 = {  3702,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_shil_status_S,3705,0,D8EC42F6B91883F4 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_SHIL_STATUS_S                     = {  3705,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_vehicle_following_info_S,3706,1,FD129C66021ED8B */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_VEHICLE_FOLLOWING_INFO_S          = {  3706,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_elmo_ref_polynomials_S,3707,1,E21242975437786 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ELMO_REF_POLYNOMIALS_S            = {  3707,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_acc_ego_model_info_S,3708,3,9CB2B3AACC575A0 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACC_EGO_MODEL_INFO_S              = {  3708,   3 };

/* Source: XDADI_AllDataOutput */
/* CASP_obstruction_info_S,3709,0,7A9EBA81C04A30EB */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_OBSTRUCTION_INFO_S                = {  3709,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_road_event_list_S,3712,5,43BCC991C2F38839 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROAD_EVENT_LIST_S                 = {  3712,   5 };

/* Source: XDADI_AllDataOutput */
/* CASP_loct_info_S,3713,3,F7A6ACF87871EEBF */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LOCT_INFO_S                       = {  3713,   3 };

/* Source: XDADI_AllDataOutput */
/* CASP_acc_info_S,3716,3,3BDB35F438C6798A */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACC_INFO_S                        = {  3716,   3 };

/* Source: XDADI_AllDataOutput */
/* CASP_emergency_steering_profile_S,3717,2,333638D51304278 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EMERGENCY_STEERING_PROFILE_S      = {  3717,   2 };

/* Source: XDADI_AllDataOutput */
/* CASP_driver_state_S,3718,0,164D410AFEF348B */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_DRIVER_STATE_S                    = {  3718,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_accf_inhibit_signals_S,3719,0,EFC35312452FADB */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ACCF_INHIBIT_SIGNALS_S            = {  3719,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_planning_to_dmod_S,3720,1,84D71C41B6D9BD89 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_PLANNING_TO_DMOD_S                = {  3720,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_slca_activation_data_S,3721,1,7866113DAEC25F4 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_SLCA_ACTIVATION_DATA_S            = {  3721,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_lane_change_plan_status_S,3722,4,4942E60E2FEBC6B */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LANE_CHANGE_PLAN_STATUS_S         = {  3722,   4 };

/* Source: XDADI_AllDataOutput */
/* CASP_collision_target_S,3723,4,BD7F525F308BB5DD */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_COLLISION_TARGET_S                = {  3723,   4 };

/* Source: XDADI_AllDataOutput */
/* CASP_lat_decel_request_S,3724,0,E11C7BC055C0977D */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LAT_DECEL_REQUEST_S               = {  3724,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_vru_lane_info_S,3725,0,E42C442B11979DD */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_VRU_LANE_INFO_S                   = {  3725,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_road_angle_estimation_S,3727,0,19AF40A2D70FC15 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROAD_ANGLE_ESTIMATION_S           = {  3727,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_fcam_cnstr_area_S,3728,0,5088E8BE844893D */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_FCAM_CNSTR_AREA_S                 = {  3728,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_crossing_target_S,3729,3,B45A6CF3AC98D95 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_CROSSING_TARGET_S                 = {  3729,   3 };

/* Source: XDADI_AllDataOutput */
/* CASP_long_plan_status_S,3731,1,C058B4CF715FFBA5 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LONG_PLAN_STATUS_S                = {  3731,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_route_plan_status_S,3732,0,618F9B72A4D555F */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROUTE_PLAN_STATUS_S               = {  3732,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_lane_objects_info_S,3733,1,24485BB98439655 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LANE_OBJECTS_INFO_S               = {  3733,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_route_plan_S,3734,2,896D86995720AFD6 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ROUTE_PLAN_S                      = {  3734,   2 };

/* Source: XDADI_AllDataOutput */
/* CASP_drsm_driver_state_S,3735,2,5F38DA37091D19 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_DRSM_DRIVER_STATE_S               = {  3735,   2 };

/* Source: XDADI_AllDataOutput */
/* CASP_eshil_target_info_S,3736,0,571756F68B9BCC */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_ESHIL_TARGET_INFO_S               = {  3736,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_hands_off_info_S,3737,2,8561A8B66ED96C5 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_HANDS_OFF_INFO_S                  = {  3737,   2 };

/* Source: XDADI_AllDataOutput */
/* CASP_lka_traject_plan_status_S,3738,0,7028832B178D37C */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LKA_TRAJECT_PLAN_STATUS_S         = {  3738,   0 };

/* Source: XDADI_AllDataOutput */
/* CASP_lcs_traject_plan_status_S,3739,1,3234C5FEDC9618 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_LCS_TRAJECT_PLAN_STATUS_S         = {  3739,   1 };

/* Source: XDADI_AllDataOutput */
/* CASP_emer_func_plan_input_S,3740,0,87B25CD894C7ED92 */
static const struct SERL_ADS_data_id_S SERL_ADS_ID_CASP_EMER_FUNC_PLAN_INPUT_S            = {  3740,   0 };


/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ADSC_BUS_INPUT_S_SIZE (5U+((1U+1U+1U+1U+1U+1U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U+1U+1U+1U+1U)))
#define SERL_ADS_ADSC_BUS_INPUT_S_SIZE ((TEMP_SA_ADSC_BUS_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ADSC_BUS_INPUT_S_SIZE) : TEMP_SA_ADSC_BUS_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ADSC_LONGITUD_CONTROL_S_SIZE (5U+(4U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_ADSC_LONGITUD_CONTROL_S_SIZE ((TEMP_SA_ADSC_LONGITUD_CONTROL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ADSC_LONGITUD_CONTROL_S_SIZE) : TEMP_SA_ADSC_LONGITUD_CONTROL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ADSC_LAT_CONTROL_S_SIZE (5U+(2U+2U+4U+1U+1U+1U))
#define SERL_ADS_ADSC_LAT_CONTROL_S_SIZE ((TEMP_SA_ADSC_LAT_CONTROL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ADSC_LAT_CONTROL_S_SIZE) : TEMP_SA_ADSC_LAT_CONTROL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_VEH_INPUT_SIGNALS_S_SIZE (5U+((4U+1U+1U+1U+1U+1U+1U)+(4U+1U+1U+1U+1U+1U+1U)+(4U+4U+2U+1U+1U+1U+1U+1U+1U)+(4U+2U+2U+2U+2U+1U+1U+1U)+(4U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(4U+2U+2U+2U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_VEH_INPUT_SIGNALS_S_SIZE ((TEMP_SA_CASP_VEH_INPUT_SIGNALS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_VEH_INPUT_SIGNALS_S_SIZE) : TEMP_SA_CASP_VEH_INPUT_SIGNALS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_DRIVER_HMI_INPUT_S_SIZE (5U+(((2U+2U+1U)+(1U*8U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U+1U)+((1U+1U+1U+1U+1U)+1U+1U+1U+1U+1U+1U+1U)+((1U+1U+1U+1U+1U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U+1U+1U+1U+1U)+1U+1U)+((1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U+1U+1U+1U+1U)+1U+1U+1U))+4U+2U+1U+1U+1U))
#define SERL_ADS_CASP_DRIVER_HMI_INPUT_S_SIZE ((TEMP_SA_CASP_DRIVER_HMI_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_DRIVER_HMI_INPUT_S_SIZE) : TEMP_SA_CASP_DRIVER_HMI_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LOT_TORQUE_INPUT_S_SIZE (5U+(4U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LOT_TORQUE_INPUT_S_SIZE ((TEMP_SA_CASP_LOT_TORQUE_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LOT_TORQUE_INPUT_S_SIZE) : TEMP_SA_CASP_LOT_TORQUE_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LOT_FUSA_INPUT_S_SIZE (5U+((4U+2U+2U+2U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_LOT_FUSA_INPUT_S_SIZE ((TEMP_SA_CASP_LOT_FUSA_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LOT_FUSA_INPUT_S_SIZE) : TEMP_SA_CASP_LOT_FUSA_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EXT_AEB_ESS_INPUT_S_SIZE (5U+(4U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EXT_AEB_ESS_INPUT_S_SIZE ((TEMP_SA_CASP_EXT_AEB_ESS_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EXT_AEB_ESS_INPUT_S_SIZE) : TEMP_SA_CASP_EXT_AEB_ESS_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACCF_GENERIC_INPUT_S_SIZE (5U+((1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U)+(1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_ACCF_GENERIC_INPUT_S_SIZE ((TEMP_SA_CASP_ACCF_GENERIC_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACCF_GENERIC_INPUT_S_SIZE) : TEMP_SA_CASP_ACCF_GENERIC_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE (5U+((((1U+1U+1U)+2U+1U+1U+1U+1U+1U+1U+1U+1U)*20U)+4U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE ((TEMP_SA_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE) : TEMP_SA_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ME4_COMMON_INFO_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ME4_COMMON_INFO_S_SIZE ((TEMP_SA_CASP_ME4_COMMON_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ME4_COMMON_INFO_S_SIZE) : TEMP_SA_CASP_ME4_COMMON_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE (5U+(((((4U+4U+4U)+2U+2U)+(((4U+4U+4U)+2U+2U)+2U+2U+2U+2U+2U+2U+1U)+(2U+1U+1U)+(2U+2U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U+2U+2U)+(2U*6U)+1U)*ARRLEN(CASP_gen_dynamic_object_list_S,objects))+((2U+2U)+2U+2U+2U+2U)+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE ((TEMP_SA_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE) : TEMP_SA_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_GEN_LANE_BOUNDARIES_S_SIZE (5U+((((4U+4U+4U+4U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)*8U)+4U+2U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_GEN_LANE_BOUNDARIES_S_SIZE ((TEMP_SA_CASP_GEN_LANE_BOUNDARIES_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_GEN_LANE_BOUNDARIES_S_SIZE) : TEMP_SA_CASP_GEN_LANE_BOUNDARIES_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_FUSA_INPUT_S_SIZE (5U+((4U+2U+2U+2U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_LAT_FUSA_INPUT_S_SIZE ((TEMP_SA_CASP_LAT_FUSA_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_FUSA_INPUT_S_SIZE) : TEMP_SA_CASP_LAT_FUSA_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE (5U+((1U+1U+1U+1U)+(2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U)+4U+2U+2U+2U+1U+1U))
#define SERL_ADS_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE ((TEMP_SA_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE) : TEMP_SA_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_TRAFFIC_RULES_S_SIZE (5U+((((2U+2U+1U+1U+1U)*8U)+1U)+(((4U+2U+1U+1U+1U+1U+1U+1U+1U+1U)*3U)+1U+1U)+4U+2U+1U+1U+1U))
#define SERL_ADS_CASP_TRAFFIC_RULES_S_SIZE ((TEMP_SA_CASP_TRAFFIC_RULES_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_TRAFFIC_RULES_S_SIZE) : TEMP_SA_CASP_TRAFFIC_RULES_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ME4_FAILSAFE_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ME4_FAILSAFE_S_SIZE ((TEMP_SA_CASP_ME4_FAILSAFE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ME4_FAILSAFE_S_SIZE) : TEMP_SA_CASP_ME4_FAILSAFE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_MAP_HORIZON_INFO_S_SIZE (5U+(((2U+1U+1U+1U+1U+1U+1U+1U)*3U)+((4U+1U+1U+1U+1U+1U)*4U)+((4U+4U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U)*10U)+((2U+2U+1U+1U+1U+1U+1U+1U+1U+1U)*10U)+(4U+4U+1U)+((4U+2U+2U)*6U)+(4U+2U+2U)+(2U+2U+1U+1U+1U+1U)+(((4U+4U)*25U)+2U)+((((1U+1U+1U+1U+1U+1U+1U)*14U)+2U+2U+1U+1U)*5U)+4U+4U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+2U+1U+1U))
#define SERL_ADS_CASP_MAP_HORIZON_INFO_S_SIZE ((TEMP_SA_CASP_MAP_HORIZON_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_MAP_HORIZON_INFO_S_SIZE) : TEMP_SA_CASP_MAP_HORIZON_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE ((TEMP_SA_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE) : TEMP_SA_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EXT_COLLISION_TARGETS_S_SIZE (5U+((((2U+2U+2U)+(2U+2U+2U)+2U+1U+1U+1U)*ARRLEN(CASP_ext_collision_targets_S,objects))+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EXT_COLLISION_TARGETS_S_SIZE ((TEMP_SA_CASP_EXT_COLLISION_TARGETS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EXT_COLLISION_TARGETS_S_SIZE) : TEMP_SA_CASP_EXT_COLLISION_TARGETS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE (5U+(((4U+4U+2U+1U)*8U)+4U+2U+1U+1U+1U))
#define SERL_ADS_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE ((TEMP_SA_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE) : TEMP_SA_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE (5U+(((2U+2U+1U+1U+1U)*8U)+4U+1U+1U+1U))
#define SERL_ADS_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE ((TEMP_SA_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE) : TEMP_SA_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_AES_ESS_FREE_PATH_S_SIZE (5U+(4U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_AES_ESS_FREE_PATH_S_SIZE ((TEMP_SA_CASP_AES_ESS_FREE_PATH_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_AES_ESS_FREE_PATH_S_SIZE) : TEMP_SA_CASP_AES_ESS_FREE_PATH_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_DMS_DRIVER_STATE_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_DMS_DRIVER_STATE_S_SIZE ((TEMP_SA_CASP_DMS_DRIVER_STATE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_DMS_DRIVER_STATE_S_SIZE) : TEMP_SA_CASP_DMS_DRIVER_STATE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE (5U+(4U+1U+1U+1U))
#define SERL_ADS_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE ((TEMP_SA_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE) : TEMP_SA_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LONGITUD_CONTROL_S_SIZE (5U+(4U+2U+2U+2U+2U+2U+2U+1U+1U+1U))
#define SERL_ADS_CASP_LONGITUD_CONTROL_S_SIZE ((TEMP_SA_CASP_LONGITUD_CONTROL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LONGITUD_CONTROL_S_SIZE) : TEMP_SA_CASP_LONGITUD_CONTROL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LOT_TORQUE_CONTROL_S_SIZE (5U+(4U+2U+2U+2U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LOT_TORQUE_CONTROL_S_SIZE ((TEMP_SA_CASP_LOT_TORQUE_CONTROL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LOT_TORQUE_CONTROL_S_SIZE) : TEMP_SA_CASP_LOT_TORQUE_CONTROL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_CONTROL_S_SIZE (5U+(4U+4U+2U+2U+1U+1U+1U))
#define SERL_ADS_CASP_LAT_CONTROL_S_SIZE ((TEMP_SA_CASP_LAT_CONTROL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_CONTROL_S_SIZE) : TEMP_SA_CASP_LAT_CONTROL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LOT_FUSA_OUTPUT_S_SIZE (5U+(((2U+2U+2U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+4U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_LOT_FUSA_OUTPUT_S_SIZE ((TEMP_SA_CASP_LOT_FUSA_OUTPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LOT_FUSA_OUTPUT_S_SIZE) : TEMP_SA_CASP_LOT_FUSA_OUTPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE ((TEMP_SA_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE) : TEMP_SA_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACC_STATE_HMI_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ACC_STATE_HMI_S_SIZE ((TEMP_SA_CASP_ACC_STATE_HMI_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACC_STATE_HMI_S_SIZE) : TEMP_SA_CASP_ACC_STATE_HMI_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_FUNC_S_SIZE (5U+((1U+1U+1U+1U+1U+1U)+(((1U+1U+1U+1U+1U)+1U)+1U+1U+1U+1U+1U+1U+1U)+(((1U+1U+1U+1U+1U+1U+1U+1U+1U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_LAT_FUNC_S_SIZE ((TEMP_SA_CASP_LAT_FUNC_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_FUNC_S_SIZE) : TEMP_SA_CASP_LAT_FUNC_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_FUSA_OUTPUT_S_SIZE (5U+(((2U+2U+1U+1U)+(1U+1U+1U+1U+1U+1U)+4U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_LAT_FUSA_OUTPUT_S_SIZE ((TEMP_SA_CASP_LAT_FUSA_OUTPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_FUSA_OUTPUT_S_SIZE) : TEMP_SA_CASP_LAT_FUSA_OUTPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_HOST_STATE_BASE_S_SIZE (5U+(4U+4U+4U+4U+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_HOST_STATE_BASE_S_SIZE ((TEMP_SA_CASP_HOST_STATE_BASE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_HOST_STATE_BASE_S_SIZE) : TEMP_SA_CASP_HOST_STATE_BASE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE (5U+((1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U*61U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+4U+1U+1U)+4U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE ((TEMP_SA_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE) : TEMP_SA_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EMER_FUNC_STATUS_HMI_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EMER_FUNC_STATUS_HMI_S_SIZE ((TEMP_SA_CASP_EMER_FUNC_STATUS_HMI_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EMER_FUNC_STATUS_HMI_S_SIZE) : TEMP_SA_CASP_EMER_FUNC_STATUS_HMI_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROAD_LOAD_ESTIMATION_S_SIZE (5U+(4U+2U+2U+2U+1U+1U))
#define SERL_ADS_CASP_ROAD_LOAD_ESTIMATION_S_SIZE ((TEMP_SA_CASP_ROAD_LOAD_ESTIMATION_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROAD_LOAD_ESTIMATION_S_SIZE) : TEMP_SA_CASP_ROAD_LOAD_ESTIMATION_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ESS_PLANNING_STATUS_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ESS_PLANNING_STATUS_S_SIZE ((TEMP_SA_CASP_ESS_PLANNING_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ESS_PLANNING_STATUS_S_SIZE) : TEMP_SA_CASP_ESS_PLANNING_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_STATUS_S_SIZE (5U+(4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LAT_STATUS_S_SIZE ((TEMP_SA_CASP_LAT_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_STATUS_S_SIZE) : TEMP_SA_CASP_LAT_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE (5U+((((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)*ARRLEN(CASP_dyn_obj_enrichment_list_S,object_enrichment))+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE ((TEMP_SA_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE) : TEMP_SA_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LONG_TARGETS_S_SIZE (5U+((((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+4U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+4U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+4U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+4U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+4U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)+4U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U)+4U+2U+1U+1U+1U)+4U+2U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LONG_TARGETS_S_SIZE ((TEMP_SA_CASP_LONG_TARGETS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LONG_TARGETS_S_SIZE) : TEMP_SA_CASP_LONG_TARGETS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LCS_ACTIVATION_DATA_S_SIZE (5U+(4U+1U+1U+2U+1U+1U))
#define SERL_ADS_CASP_LCS_ACTIVATION_DATA_S_SIZE ((TEMP_SA_CASP_LCS_ACTIVATION_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LCS_ACTIVATION_DATA_S_SIZE) : TEMP_SA_CASP_LCS_ACTIVATION_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ELK_ACTIVATION_DATA_S_SIZE (5U+(4U+4U+4U+4U+4U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ELK_ACTIVATION_DATA_S_SIZE ((TEMP_SA_CASP_ELK_ACTIVATION_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ELK_ACTIVATION_DATA_S_SIZE) : TEMP_SA_CASP_ELK_ACTIVATION_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE (5U+(4U+2U+2U+2U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE ((TEMP_SA_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE) : TEMP_SA_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROAD_MODEL_S_SIZE (5U+((((4U+2U+2U)*6U)+((4U+2U+2U)+(4U+2U+1U+1U+1U+1U+1U+1U+1U+1U)+2U+1U+1U)+((4U+2U+2U)+2U+1U)+4U+1U+1U+1U+1U)+(((4U+4U+4U+4U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)*8U)+(((4U+4U+4U+4U)+2U+2U)*4U)+((((4U+2U+1U+1U+1U+1U+1U+1U+1U+1U)*3U)+1U+1U)*5U)+(((2U+(1U*6U)+(1U*6U)+(1U*6U)+1U)*3U)+2U+2U+2U+1U+1U+1U+1U+1U)+4U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ROAD_MODEL_S_SIZE ((TEMP_SA_CASP_ROAD_MODEL_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROAD_MODEL_S_SIZE) : TEMP_SA_CASP_ROAD_MODEL_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LONG_PLANNING_S_SIZE (5U+((4U+4U+4U+4U+4U)+(2U+2U+2U+2U+2U+2U)+(2U+2U+2U+2U+2U+2U)+(2U+2U+2U+2U+2U+2U)+(2U+2U+2U+2U+2U+2U)+(2U+2U+2U+2U+2U+2U)+(2U+2U+2U+2U+2U+2U)+4U+4U+4U+4U+4U+4U+4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LONG_PLANNING_S_SIZE ((TEMP_SA_CASP_LONG_PLANNING_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LONG_PLANNING_S_SIZE) : TEMP_SA_CASP_LONG_PLANNING_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LATERAL_PLANNING_S_SIZE (5U+(((4U*6U)+4U+4U+4U)+((4U*6U)+4U+4U+4U)+4U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LATERAL_PLANNING_S_SIZE ((TEMP_SA_CASP_LATERAL_PLANNING_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LATERAL_PLANNING_S_SIZE) : TEMP_SA_CASP_LATERAL_PLANNING_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_SLCA_HMI_OUTPUT_S_SIZE (5U+((4U+4U)+4U+1U+1U+1U))
#define SERL_ADS_CASP_SLCA_HMI_OUTPUT_S_SIZE ((TEMP_SA_CASP_SLCA_HMI_OUTPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_SLCA_HMI_OUTPUT_S_SIZE) : TEMP_SA_CASP_SLCA_HMI_OUTPUT_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ONCOMING_VEHICLES_INFO_S_SIZE (5U+((2U+2U+2U+1U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_ONCOMING_VEHICLES_INFO_S_SIZE ((TEMP_SA_CASP_ONCOMING_VEHICLES_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ONCOMING_VEHICLES_INFO_S_SIZE) : TEMP_SA_CASP_ONCOMING_VEHICLES_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ROMO_DBG_DATA_S_SIZE (5U+(4U+4U+4U+4U+4U+2U+2U+(1U*8U)+(1U*10U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_ROMO_DBG_DATA_S_SIZE ((TEMP_SA_ROMO_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ROMO_DBG_DATA_S_SIZE) : TEMP_SA_ROMO_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_EFUL_DBG_DATA_S_SIZE (5U+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_EFUL_DBG_DATA_S_SIZE ((TEMP_SA_EFUL_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_EFUL_DBG_DATA_S_SIZE) : TEMP_SA_EFUL_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ALFU_DBG_DATA_S_SIZE (5U+((2U+2U+1U+1U+1U)+(((1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(4U+4U+4U+4U+4U+4U+4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(4U+4U+1U+1U+1U+1U+1U+1U)+(4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U))+(4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+4U+2U+2U+2U+2U)+(1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U)+(1U)+1U)+((1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+2U+2U+1U+1U+1U+1U+1U+1U)+(2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(4U+4U+1U+1U+1U+1U+1U+1U+1U+1U+1U)))
#define SERL_ADS_ALFU_DBG_DATA_S_SIZE ((TEMP_SA_ALFU_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ALFU_DBG_DATA_S_SIZE) : TEMP_SA_ALFU_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ACCF_DBG_DATA_S_SIZE (5U+(4U+4U+4U+4U+4U+4U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_ACCF_DBG_DATA_S_SIZE ((TEMP_SA_ACCF_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ACCF_DBG_DATA_S_SIZE) : TEMP_SA_ACCF_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_RLES_DBG_DATA_S_SIZE (5U+(4U+4U+4U+4U+4U+4U+4U+4U+4U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U))
#define SERL_ADS_RLES_DBG_DATA_S_SIZE ((TEMP_SA_RLES_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_RLES_DBG_DATA_S_SIZE) : TEMP_SA_RLES_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_EGPR_DBG_DATA_S_SIZE (5U+(4U+4U+4U+(2U*32U)+(2U*32U)+(2U*32U)+(2U*32U)))
#define SERL_ADS_EGPR_DBG_DATA_S_SIZE ((TEMP_SA_EGPR_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_EGPR_DBG_DATA_S_SIZE) : TEMP_SA_EGPR_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_LOTQ_DBG_DATA_S_SIZE (5U+(2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U))
#define SERL_ADS_LOTQ_DBG_DATA_S_SIZE ((TEMP_SA_LOTQ_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_LOTQ_DBG_DATA_S_SIZE) : TEMP_SA_LOTQ_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_FUSA_DBG_DATA_S_SIZE (5U+((2U+1U+1U)+(4U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U)))
#define SERL_ADS_FUSA_DBG_DATA_S_SIZE ((TEMP_SA_FUSA_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_FUSA_DBG_DATA_S_SIZE) : TEMP_SA_FUSA_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_LACT_DBG_DATA_S_SIZE (5U+(2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U))
#define SERL_ADS_LACT_DBG_DATA_S_SIZE ((TEMP_SA_LACT_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_LACT_DBG_DATA_S_SIZE) : TEMP_SA_LACT_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_LOCT_DBG_DATA_S_SIZE (5U+(((4U+2U+2U+1U+1U+1U+1U)+(4U+2U+2U+1U+1U+1U+1U)+(4U+2U+2U+1U+1U+1U+1U)+(4U+2U+2U+1U+1U+1U+1U)+(4U+2U+2U+1U+1U+1U+1U))+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(4U+4U+4U+4U+4U+4U+4U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U)+((4U+4U+4U+2U+2U+2U+2U+2U+2U+1U+1U+1U)+(4U+4U+4U+2U+2U+2U+2U+2U+2U+1U+1U+1U)+(4U+4U+4U+2U+2U+2U+2U+2U+2U+1U+1U+1U)+(4U+4U+4U+2U+2U+2U+2U+2U+2U+1U+1U+1U)+(4U+4U+4U+2U+2U+2U+2U+2U+2U+1U+1U+1U)+1U)+(4U+4U+4U+4U+2U+2U+2U+2U+2U+1U+1U+1U+1U)))
#define SERL_ADS_LOCT_DBG_DATA_S_SIZE ((TEMP_SA_LOCT_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_LOCT_DBG_DATA_S_SIZE) : TEMP_SA_LOCT_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ESPL_DBG_DATA_S_SIZE (5U+(((4U+4U)+4U)+1U+1U+1U+1U))
#define SERL_ADS_ESPL_DBG_DATA_S_SIZE ((TEMP_SA_ESPL_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ESPL_DBG_DATA_S_SIZE) : TEMP_SA_ESPL_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_LAAP_DBG_DATA_S_SIZE (5U+(((4U+4U)+4U)+4U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_LAAP_DBG_DATA_S_SIZE ((TEMP_SA_LAAP_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_LAAP_DBG_DATA_S_SIZE) : TEMP_SA_LAAP_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_TRAC_DBG_DATA_S_SIZE (5U+((1U+1U+1U+1U+1U+1U+1U)+(4U+1U+1U+1U+1U+1U+1U)+(4U+1U+1U+1U)+(4U+2U+1U+1U+1U+1U)+(4U+1U+1U+1U+1U)+(4U+1U+1U+1U+1U)+((4U*6U)+4U+(2U*6U)+(1U*6U)+(1U*6U)+1U+(1U*6U))+(4U+1U+1U+1U)+(4U+4U+1U+1U+1U)+(4U+2U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(((2U+2U)*6U)+((2U+2U)*6U)+((2U+2U)*6U)+1U)+4U+(1U*4U)+1U+1U))
#define SERL_ADS_TRAC_DBG_DATA_S_SIZE ((TEMP_SA_TRAC_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_TRAC_DBG_DATA_S_SIZE) : TEMP_SA_TRAC_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_OBEN_DBG_DATA_S_SIZE (5U+((4U+4U+4U+4U+4U+4U+1U)+(((4U*6U)+(4U*6U)+(4U*4U)+2U+1U)*40U)+(((1U*6U)+(1U*4U)+1U)*10U)+4U+4U))
#define SERL_ADS_OBEN_DBG_DATA_S_SIZE ((TEMP_SA_OBEN_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_OBEN_DBG_DATA_S_SIZE) : TEMP_SA_OBEN_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_LOTR_DBG_DATA_S_SIZE (5U+((4U+4U+4U+4U+4U+4U+4U+4U+4U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)*40U)+(((1U*8U)+(1U*8U)+1U+1U)*40U)+(1U+1U)+(((4U*11U)+1U+1U+(1U*11U))*35U)+4U+4U+4U+2U+1U+1U))
#define SERL_ADS_LOTR_DBG_DATA_S_SIZE ((TEMP_SA_LOTR_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_LOTR_DBG_DATA_S_SIZE) : TEMP_SA_LOTR_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ONCD_DBG_DATA_S_SIZE (5U+((2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U)+(2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U)+(2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U)+1U))
#define SERL_ADS_ONCD_DBG_DATA_S_SIZE ((TEMP_SA_ONCD_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ONCD_DBG_DATA_S_SIZE) : TEMP_SA_ONCD_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_SHIL_DBG_DATA_S_SIZE (5U+(((1U+1U+1U+1U+1U)+(1U+1U)+(1U+1U)+(1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U)+(1U+1U+1U)+(1U+1U+1U)+(1U+1U)+(1U+1U))+(1U)+(1U)+(1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+2U+2U))
#define SERL_ADS_SHIL_DBG_DATA_S_SIZE ((TEMP_SA_SHIL_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_SHIL_DBG_DATA_S_SIZE) : TEMP_SA_SHIL_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_VEFO_DBG_DATA_S_SIZE (5U+(((4U+4U)+((2U+2U)+2U))+4U+4U+4U+2U+1U))
#define SERL_ADS_VEFO_DBG_DATA_S_SIZE ((TEMP_SA_VEFO_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_VEFO_DBG_DATA_S_SIZE) : TEMP_SA_VEFO_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ALCD_DBG_DATA_S_SIZE (5U+(2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+2U))
#define SERL_ADS_ALCD_DBG_DATA_S_SIZE ((TEMP_SA_ALCD_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ALCD_DBG_DATA_S_SIZE) : TEMP_SA_ALCD_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_DADI_DBG_ERRTS_S_SIZE (5U+(((2U+(1U*8U))*ARRLEN(DADI_dbg_errts_S,errts))+1U+1U))
#define SERL_ADS_DADI_DBG_ERRTS_S_SIZE ((TEMP_SA_DADI_DBG_ERRTS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_DADI_DBG_ERRTS_S_SIZE) : TEMP_SA_DADI_DBG_ERRTS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_DRSM_DBG_DATA_S_SIZE (5U+(((4U+1U)+(4U+1U)+(4U+1U)+(4U+1U)+(4U+1U)+(4U+1U)+4U+4U+4U+4U+1U)+4U+2U+2U))
#define SERL_ADS_DRSM_DBG_DATA_S_SIZE ((TEMP_SA_DRSM_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_DRSM_DBG_DATA_S_SIZE) : TEMP_SA_DRSM_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ROPL_DBG_DATA_S_SIZE (5U+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_ROPL_DBG_DATA_S_SIZE ((TEMP_SA_ROPL_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ROPL_DBG_DATA_S_SIZE) : TEMP_SA_ROPL_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_HODL_DBG_DATA_S_SIZE (5U+(4U+4U+4U+4U+4U+4U+4U+4U+4U+4U))
#define SERL_ADS_HODL_DBG_DATA_S_SIZE ((TEMP_SA_HODL_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_HODL_DBG_DATA_S_SIZE) : TEMP_SA_HODL_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_HODN_DBG_DATA_S_SIZE (5U+(4U+4U))
#define SERL_ADS_HODN_DBG_DATA_S_SIZE ((TEMP_SA_HODN_DBG_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_HODN_DBG_DATA_S_SIZE) : TEMP_SA_HODN_DBG_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ADSM_20MS_RUNTIME_INFO_S_SIZE (5U+((4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)))
#define SERL_ADS_ADSM_20MS_RUNTIME_INFO_S_SIZE ((TEMP_SA_ADSM_20MS_RUNTIME_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ADSM_20MS_RUNTIME_INFO_S_SIZE) : TEMP_SA_ADSM_20MS_RUNTIME_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_ADSM_40MS_RUNTIME_INFO_S_SIZE (5U+((4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)+(4U+4U)))
#define SERL_ADS_ADSM_40MS_RUNTIME_INFO_S_SIZE ((TEMP_SA_ADSM_40MS_RUNTIME_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_ADSM_40MS_RUNTIME_INFO_S_SIZE) : TEMP_SA_ADSM_40MS_RUNTIME_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EGO_PATH_GEN_S_SIZE (5U+((4U+4U+4U+4U)+4U+4U+4U+1U+1U+1U))
#define SERL_ADS_CASP_EGO_PATH_GEN_S_SIZE ((TEMP_SA_CASP_EGO_PATH_GEN_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EGO_PATH_GEN_S_SIZE) : TEMP_SA_CASP_EGO_PATH_GEN_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EGO_LANE_CHANGE_S_SIZE (5U+(4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EGO_LANE_CHANGE_S_SIZE ((TEMP_SA_CASP_EGO_LANE_CHANGE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EGO_LANE_CHANGE_S_SIZE) : TEMP_SA_CASP_EGO_LANE_CHANGE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_SHIL_STATUS_S_SIZE (5U+(4U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_SHIL_STATUS_S_SIZE ((TEMP_SA_CASP_SHIL_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_SHIL_STATUS_S_SIZE) : TEMP_SA_CASP_SHIL_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE (5U+((4U+4U+4U+4U)+4U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE ((TEMP_SA_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE) : TEMP_SA_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ELMO_REF_POLYNOMIALS_S_SIZE (5U+((4U+4U+4U+4U)+(4U+4U+4U+4U)+(4U+4U+4U+4U)+(4U+4U+4U+4U)+4U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ELMO_REF_POLYNOMIALS_S_SIZE ((TEMP_SA_CASP_ELMO_REF_POLYNOMIALS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ELMO_REF_POLYNOMIALS_S_SIZE) : TEMP_SA_CASP_ELMO_REF_POLYNOMIALS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACC_EGO_MODEL_INFO_S_SIZE (5U+((4U+2U+1U+1U)+(((4U+2U+1U+1U+1U+1U+1U+1U+1U+1U)*3U)+1U+1U)+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ACC_EGO_MODEL_INFO_S_SIZE ((TEMP_SA_CASP_ACC_EGO_MODEL_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACC_EGO_MODEL_INFO_S_SIZE) : TEMP_SA_CASP_ACC_EGO_MODEL_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_OBSTRUCTION_INFO_S_SIZE (5U+(4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_OBSTRUCTION_INFO_S_SIZE ((TEMP_SA_CASP_OBSTRUCTION_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_OBSTRUCTION_INFO_S_SIZE) : TEMP_SA_CASP_OBSTRUCTION_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROAD_EVENT_LIST_S_SIZE (5U+(((4U+2U+2U)*6U)+((4U+2U+2U)+(4U+2U+1U+1U+1U+1U+1U+1U+1U+1U)+2U+1U+1U)+((4U+2U+2U)+2U+1U)+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ROAD_EVENT_LIST_S_SIZE ((TEMP_SA_CASP_ROAD_EVENT_LIST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROAD_EVENT_LIST_S_SIZE) : TEMP_SA_CASP_ROAD_EVENT_LIST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LOCT_INFO_S_SIZE (5U+(4U+2U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LOCT_INFO_S_SIZE ((TEMP_SA_CASP_LOCT_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LOCT_INFO_S_SIZE) : TEMP_SA_CASP_LOCT_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACC_INFO_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ACC_INFO_S_SIZE ((TEMP_SA_CASP_ACC_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACC_INFO_S_SIZE) : TEMP_SA_CASP_ACC_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE (5U+(((4U+4U+4U+4U)+((4U*6U)+4U+4U+4U)+((4U*6U)+4U+4U+4U)+4U+1U+1U)+4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE ((TEMP_SA_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE) : TEMP_SA_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_DRIVER_STATE_S_SIZE (5U+(4U+2U+2U+2U+2U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_DRIVER_STATE_S_SIZE ((TEMP_SA_CASP_DRIVER_STATE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_DRIVER_STATE_S_SIZE) : TEMP_SA_CASP_DRIVER_STATE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE (5U+((4U+4U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+((1U*61U)+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+(1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE ((TEMP_SA_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE) : TEMP_SA_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_PLANNING_TO_DMOD_S_SIZE (5U+((2U+2U)+(2U+2U)+4U+2U+1U+1U))
#define SERL_ADS_CASP_PLANNING_TO_DMOD_S_SIZE ((TEMP_SA_CASP_PLANNING_TO_DMOD_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_PLANNING_TO_DMOD_S_SIZE) : TEMP_SA_CASP_PLANNING_TO_DMOD_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_SLCA_ACTIVATION_DATA_S_SIZE (5U+(4U+2U+2U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_SLCA_ACTIVATION_DATA_S_SIZE ((TEMP_SA_CASP_SLCA_ACTIVATION_DATA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_SLCA_ACTIVATION_DATA_S_SIZE) : TEMP_SA_CASP_SLCA_ACTIVATION_DATA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE (5U+(4U+(2U*3U)+2U+2U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE ((TEMP_SA_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE) : TEMP_SA_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_COLLISION_TARGET_S_SIZE (5U+((((4U+4U+4U)+2U+2U)+2U+2U+2U+2U+2U+2U+1U)+4U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_COLLISION_TARGET_S_SIZE ((TEMP_SA_CASP_COLLISION_TARGET_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_COLLISION_TARGET_S_SIZE) : TEMP_SA_CASP_COLLISION_TARGET_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LAT_DECEL_REQUEST_S_SIZE (5U+(4U+2U+2U+1U+1U+1U))
#define SERL_ADS_CASP_LAT_DECEL_REQUEST_S_SIZE ((TEMP_SA_CASP_LAT_DECEL_REQUEST_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LAT_DECEL_REQUEST_S_SIZE) : TEMP_SA_CASP_LAT_DECEL_REQUEST_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_VRU_LANE_INFO_S_SIZE (5U+((2U+2U+2U+1U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U+1U)+(2U+2U+2U+1U+1U+1U+1U)+4U+1U+1U))
#define SERL_ADS_CASP_VRU_LANE_INFO_S_SIZE ((TEMP_SA_CASP_VRU_LANE_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_VRU_LANE_INFO_S_SIZE) : TEMP_SA_CASP_VRU_LANE_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE (5U+(4U+2U+2U+2U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE ((TEMP_SA_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE) : TEMP_SA_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_FCAM_CNSTR_AREA_S_SIZE (5U+(((2U+2U+2U+2U+2U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U)*10U)+4U+1U+1U+1U))
#define SERL_ADS_CASP_FCAM_CNSTR_AREA_S_SIZE ((TEMP_SA_CASP_FCAM_CNSTR_AREA_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_FCAM_CNSTR_AREA_S_SIZE) : TEMP_SA_CASP_FCAM_CNSTR_AREA_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_CROSSING_TARGET_S_SIZE (5U+(((4U+4U+4U)+2U+2U)+((4U+4U+4U)+2U+2U+2U+2U)+(2U+2U+2U)+(2U+2U+2U)+4U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_CROSSING_TARGET_S_SIZE ((TEMP_SA_CASP_CROSSING_TARGET_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_CROSSING_TARGET_S_SIZE) : TEMP_SA_CASP_CROSSING_TARGET_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LONG_PLAN_STATUS_S_SIZE (5U+((1U+1U+1U+1U+1U)+4U+2U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LONG_PLAN_STATUS_S_SIZE ((TEMP_SA_CASP_LONG_PLAN_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LONG_PLAN_STATUS_S_SIZE) : TEMP_SA_CASP_LONG_PLAN_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROUTE_PLAN_STATUS_S_SIZE (5U+(4U+1U+1U+1U))
#define SERL_ADS_CASP_ROUTE_PLAN_STATUS_S_SIZE ((TEMP_SA_CASP_ROUTE_PLAN_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROUTE_PLAN_STATUS_S_SIZE) : TEMP_SA_CASP_ROUTE_PLAN_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LANE_OBJECTS_INFO_S_SIZE (5U+(((2U+2U+2U+2U+1U+1U+1U+1U)*10U)+((2U+2U+2U+2U+1U+1U+1U+1U)*10U)+((2U+2U+2U+2U+1U+1U+1U+1U)*5U)+((2U+2U+2U+2U+1U+1U+1U+1U)*5U)+((2U+2U+2U+2U+1U+1U+1U+1U)*10U)+4U+1U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LANE_OBJECTS_INFO_S_SIZE ((TEMP_SA_CASP_LANE_OBJECTS_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LANE_OBJECTS_INFO_S_SIZE) : TEMP_SA_CASP_LANE_OBJECTS_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ROUTE_PLAN_S_SIZE (5U+((1U+1U+1U+1U+1U)+4U+2U+2U+2U+2U+2U+1U+1U+1U+1U+1U+1U+1U+(1U*3U)+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ROUTE_PLAN_S_SIZE ((TEMP_SA_CASP_ROUTE_PLAN_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ROUTE_PLAN_S_SIZE) : TEMP_SA_CASP_ROUTE_PLAN_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_DRSM_DRIVER_STATE_S_SIZE (5U+(4U+1U+1U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_DRSM_DRIVER_STATE_S_SIZE ((TEMP_SA_CASP_DRSM_DRIVER_STATE_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_DRSM_DRIVER_STATE_S_SIZE) : TEMP_SA_CASP_DRSM_DRIVER_STATE_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_ESHIL_TARGET_INFO_S_SIZE (5U+((2U+2U+1U)+4U+2U+2U+2U+1U+1U+1U+1U))
#define SERL_ADS_CASP_ESHIL_TARGET_INFO_S_SIZE ((TEMP_SA_CASP_ESHIL_TARGET_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_ESHIL_TARGET_INFO_S_SIZE) : TEMP_SA_CASP_ESHIL_TARGET_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_HANDS_OFF_INFO_S_SIZE (5U+((4U+1U+1U)+4U+2U+2U+2U+1U+1U))
#define SERL_ADS_CASP_HANDS_OFF_INFO_S_SIZE ((TEMP_SA_CASP_HANDS_OFF_INFO_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_HANDS_OFF_INFO_S_SIZE) : TEMP_SA_CASP_HANDS_OFF_INFO_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE (5U+(4U+1U+1U+1U+1U))
#define SERL_ADS_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE ((TEMP_SA_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE) : TEMP_SA_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE (5U+(4U+1U+2U+1U+1U))
#define SERL_ADS_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE ((TEMP_SA_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE) : TEMP_SA_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE)

/*9=2(ID)+1(version)+2(length)+4(extended_length if length >= U16_MAX))*/
#define TEMP_SA_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE (5U+(4U+2U+2U+1U+1U+1U+1U+1U))
#define SERL_ADS_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE ((TEMP_SA_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE >= U16_MAX) ? (4U+TEMP_SA_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE) : TEMP_SA_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE)

#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_DATA_IDS_H */

