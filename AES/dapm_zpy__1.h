#ifndef _DAPM_ZPY_H
#define _DAPM_ZPY_H

#include "dapm_typ.h"
#include "capp.h"
#include "errt.h"
#include "gl2d_types.h"

/**
 * max number of zipy contour points
 * 6 pts of vehicle's left side + 4 exterior mirror points
 * points nmay be zero, but need to be consequtive
 * Attention! check the related value in mopc_zpy.h
 */
#define DAPM_ZPY_MAX_HASH_SIZE 8
#define DAPM_ZPY_MAX_TAG_SIZE 20
#define DAPM_ZPY_MAX_DPL_SIZE 8

/* USPM RELEASE VERSION INFORMATION */
/**
 * maximum number of characters for the ULS version info
 * syntax:
 * 076003001002
 * 076 - major release number e.g. USPM_076
 * 003 - release candidate / eng release e.g. 003
 * 001 - hotfix / branch based on ENG release e.g. 001
 * 002 - hotfix on ENG release branch e.g. 002
 */
#  define DAPM_ZPY_MAX_NUM_VERSION 12

struct DAPM_zpy_uls_data_S
{
    u32 ulsd_runtime;
    u32 ulfx_runtime;
    u32 didh_uls_runtime;
    u32 uls_runtime;
    u32 uls_calltime;
    u32 uls_driver_runtime;
    u32 uls_driver_calltime;
    u32 uls_odom_timestamp_2us;
    u8 uls_out_fun_in_data_counter;
    u8 fun_out_uls_in_data_counter;
    struct DAPM_state_data_S dapm_uls_state;
    struct ERRT_zipy_data_S errt_data;
    u32 uls_meas_timestamp_2us;
    u8 num_missed_measurements;
    u32 uls_exec_start_timestamp_2us;
    u8 uls_version_info[DAPM_ZPY_MAX_NUM_VERSION];
};

struct DAPM_zpy_bsd_data_S
{
    u32 bsd_calltime;
    u32 bsd_runtime;
    u32 dsfe_runtime;
    u32 bsd_exec_start_timestamp_2us;
    struct DAPM_state_data_S dapm_bsd_state;
    struct ERRT_zipy_data_S errt_data;
};

#define DAPM_ZPY_VIN_SIZE 30

/* Unique identifier for the vehicle (Vehicle Identification Number).
 * Intended for data capture purposes only. SOP projects can set it to zeros */
struct DAPM_zpy_vin_S
{
    u8 data[DAPM_ZPY_VIN_SIZE];
    bool_T is_valid;
};

struct DAPM_zpy_version_S
{
    u8 hash[DAPM_ZPY_MAX_HASH_SIZE]; /* used commit hash */
    u8 tag[DAPM_ZPY_MAX_TAG_SIZE]; /* used commit tag, if no tag then it is empty */
    u8 name[DAPM_ZPY_MAX_DPL_SIZE]; /* name of the block for which the information is sent: LSMS/USPM/CV */
};

#endif /* _DAPM_ZPY_H */
