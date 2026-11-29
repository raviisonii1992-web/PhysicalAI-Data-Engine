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


/** \file zipy.h
 *
 * Kalman odometry online learner.
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Anto Michael, DSF </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> XXXX                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All>                           </td></tr>
 * </table>
 */

#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "zipy.h"
#include "dapm_tsk.h"

#include "serl_dstd.h"

#ifdef DAPM_ZPY_SPOC_ENABLE
#  include "spoc.h"
#endif

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_CLIENT == F_DAS_ON)
#include "avpw.h"
#endif


#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
# include "rutm.h"
# include "serl_dap_rutm_zpy.h"
#endif

#include "das_version.h"

#define XSTR(x) STR(x)
#define STR(x) #x

#ifdef DAPM_ZPY_SPOC_ENABLE
static struct SPOC_metadata_S zipy1_spoc;
#endif

static struct DAPM_zpy_vin_S zpy_vin_data;
u8 standard_zpy_msg_seq_cycle = 0;
u8 standard_zpy_20ms_msg_seq_cycle = 0;

#ifdef ETHERNET_ENABLED
u8 eth_ext_msg_seq_cycle = 0;
extern void ETHAPP_sendMsg(u8 msg_index, const u8* buffer, u16 length);
#endif

void ZIPY_SetVinInfo(struct DAPM_zpy_vin_S* zpy_vin)
{
    zpy_vin_data = *zpy_vin;
}

void DAPM_ZpyInit(void)
{
#if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON))
    DAPM_UlsZpyInit();
#endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON) && (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON))
    DAPM_FunZpyInit();
#endif
#if ((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON))
    DAPM_VctZpyInit();
#endif
#if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON) && (F_DAS_SEND_BSD_ZPY_DATA_1 == F_DAS_ON))
    DAPM_BsdZpyInit();
#endif

    standard_zpy_msg_seq_cycle = 0;
    standard_zpy_20ms_msg_seq_cycle = 0;

#ifdef DAPM_ZPY_SPOC_ENABLE
    SPOC_Init(&zipy1_spoc, A_DAS_ZIPY1_SPOC_SIZE);
#endif

    memset(&zpy_vin_data, 0, sizeof(zpy_vin_data));
}

#define ZPY_HEADER_VER 0

static void PrepareZipyHeader(u8 serialized_buffer[], const u8 msg_seq_cnt, const u32 stream_length)
{
    u32 tmp_pos;
    serialized_buffer[0] = 4; /* SOC ID */
    serialized_buffer[1] = msg_seq_cnt; /* sequence cylce id */

    tmp_pos = 2;
    Encode_u16(&serialized_buffer[0], &tmp_pos, U16_MAX);           /* old length */
    Encode_u8(&serialized_buffer[0], &tmp_pos, ZPY_HEADER_VER);     /* header version */
    Encode_u32(&serialized_buffer[0], &tmp_pos, stream_length);  /* actual length */
}

#ifdef DAS_LSMS_TAG
#define LOCAL_LSMS_TAG XSTR(DAS_LSMS_TAG)
#else
#define LOCAL_LSMS_TAG NULL
#endif

#ifdef DAS_OBJD_TAG
#define LOCAL_OBJD_TAG XSTR(DAS_OBJD_TAG)
#else
#define LOCAL_OBJD_TAG NULL
#endif

#ifdef DAS_AVP_TAG
#define LOCAL_AVP_TAG XSTR(DAS_AVP_TAG)
#else
#define LOCAL_AVP_TAG NULL
#endif

#ifdef DAS_AVPW_TAG
#define LOCAL_AVPW_TAG XSTR(DAS_AVPW_TAG)
#else
#define LOCAL_AVPW_TAG NULL
#endif

/**
 * Populates a DAPM_zpy_version_S structure with the commit hash, tag, and subsystem name.
 *
 * @param[out] zpy_version_data: Pointer to destination structure
 * @param[in]  hash_str: Commit hash string (or NULL)
 * @param[in]  tag_str:  Commit tag string (or NULL)
 * @param[in]  name_str: Subsystem identifier string (e.g. "LSMS", "OBJD", "AVP", "AVPW")
 */
static void GenerateVersionZpyData(struct DAPM_zpy_version_S *zpy_version_data, const char* hash_str, const char* tag_str, const char* name_str)
{
    (void)memset(zpy_version_data, 0, sizeof(struct DAPM_zpy_version_S));

    if (hash_str != NULL)
    {
        for (u8 i = 0; ((i < DAPM_ZPY_MAX_HASH_SIZE) && (hash_str[i] != '\0')); i++)
        {
            zpy_version_data->hash[i] = (u8)hash_str[i];
        }
    }

    if (tag_str != NULL)
    {
        for (u8 i = 0; ((i < DAPM_ZPY_MAX_TAG_SIZE) && (tag_str[i] != '\0')); i++)
        {
            zpy_version_data->tag[i] = (u8)tag_str[i];
        }
    }

    if (name_str != NULL)
    {
        for (u8 i = 0; ((i < DAPM_ZPY_MAX_DPL_SIZE) && (name_str[i] != '\0')); i++)
        {
            zpy_version_data->name[i] = (u8)name_str[i];
        }
    }
}

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
static u32 GetRutmZpyStream(u8 data[], const u32 buffer_size)
{
    struct RUTM_zpy_data_S rt_info;

    rt_info.max_num_modules = RUTM_ZPY_NUM_MODULES;
    rt_info.num_modules = RUTM_ZPY_NUM_MODULES;

    for (u8 i = 0; i < RUTM_ZPY_NUM_MODULES; i++)
    {
        memcpy(&rt_info.modules[i].name[0], &zpy_rtm_module_group[i].name[0], RUTM_ZPY_NUM_NAME_CHAR);

        /* Note: for RUTM enums that are used outside of the ZIPY context (zipy is 40 ms in most integrations),
         *       there is a risk here that if the 4 bytes of the runtime.current variable
         *       are not copied in one shot, then the value in ZIPY is junk.
         *       However memory accesses is most compilers are 4 bytes and so the risk is not present.
         *       Also even if it happens, it just affects the logged runtime and is in no way a risk
         *       to the standard software execution. */
        rt_info.modules[i].runtime_us = RUTM_runtime[zpy_rtm_module_group[i].runtime_macro].runtime.current;
    }

    return SERL_DAP_EncodeStruct_RUTM_zpy_data_S(data, buffer_size, &rt_info);
}
#endif
#  if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
u32 DAPM_ZpyCompleteCycleGet20msData(u8 data[], const u32 buffer_size)
{
    /*The first [0-8] bytes are reserved for ZipyHeader*/
    u32 current_serl_pos = 9;

    standard_zpy_20ms_msg_seq_cycle++ ;
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    current_serl_pos += ADSM_GetZipyData20ms(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif
    {
        struct DAPM_zpy_version_S zpy_version_data;

        /* Serialize subsystem version fingerprints (LSMS, OBJD, AVP, AVPW) */
#ifdef DAS_LSMS_HASH
        GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_LSMS_HASH), LOCAL_LSMS_TAG, "LSMS");
        current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#ifdef DAS_OBJD_HASH
        GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_OBJD_HASH), LOCAL_OBJD_TAG, "OBJD");
        current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
#ifdef DAS_AVP_HASH
        GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_AVP_HASH), LOCAL_AVP_TAG, "AVP");
        current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#ifdef DAS_AVPW_HASH
        GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_AVPW_HASH), LOCAL_AVPW_TAG, "AVPW");
        current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#endif
    }

    PrepareZipyHeader(data, standard_zpy_20ms_msg_seq_cycle, current_serl_pos);

    return current_serl_pos;
}
#endif
u32 DAPM_ZpyCompleteCycleGetData(u8 data[], const u32 buffer_size)
{
    u32 current_serl_pos = 9;

    standard_zpy_msg_seq_cycle++;

#ifdef DAPM_ZPY_SPOC_ENABLE
    if (zipy1_spoc.chunk_size <= (u16)A_DAS_ZIPY1_SPOC_SIZE)
    {
        struct SPOC_data_S spoc_data;
        const struct DAPM_config_S* ptr_das_cfg;
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
        const struct DADI_full_cfg_S* ptr_adsp_cfg;
#endif
        bool_T is_config_valid = XDAPM_GetPtrToDapmCfg(&ptr_das_cfg);

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
        is_config_valid = is_config_valid && XDAPM_GetPtrToAdspCfg(&ptr_adsp_cfg);
#endif

        if (is_config_valid == TRUE)
        {
            SPOC_GetNextData(&zipy1_spoc, &spoc_data, ptr_das_cfg
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                             , ptr_adsp_cfg
#endif
                             );

            memcpy(&data[current_serl_pos], &spoc_data.data[0], zipy1_spoc.chunk_size);
            current_serl_pos += zipy1_spoc.chunk_size;
        }
    }
#endif

#if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON))
# ifdef ETHERNET_ENABLED /* Data can be sent out immediately */
    u8 serl_uls_buffer[4U + DAPM_ULS_ZPY_STREAM_SIZE];
    const u16 uls_serl_size = (u16)DAPM_UlsPopZpyStream(&serl_uls_buffer[4], (sizeof(serl_uls_buffer) - 4u));

    if( uls_serl_size > 0U  )
    {
        const u16 serl_uls_buff_size = uls_serl_size + 4U;
        u32 tmp_pos = 2;
        serl_uls_buffer[0] = 4; /* SOC ID */
        serl_uls_buffer[1] = eth_ext_msg_seq_cycle;        /* sequence cycle id */
        eth_ext_msg_seq_cycle = eth_ext_msg_seq_cycle + 1U; 
        Encode_u16(&serl_uls_buffer[0], &tmp_pos, serl_uls_buff_size);

        ETHAPP_sendMsg((u8)XETHAPP_ZIPY_ULS_DATA_MSG_ID, &serl_uls_buffer[0], serl_uls_buff_size);
    }
# else /* ETHERNET_ENABLED */
    current_serl_pos += DAPM_UlsPopZpyStream(&data[current_serl_pos], buffer_size - current_serl_pos);
# endif /* ETHERNET_ENABLED */
#endif

#if (F_DPL_DAS_FUN == F_DAS_ON)
# if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    current_serl_pos += DAPM_ObjGetZpyData(&data[current_serl_pos], buffer_size - current_serl_pos);
# endif
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON) && (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON))
    current_serl_pos += DAPM_FunGetZpyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif
#if ((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON))
    current_serl_pos += DAPM_VctGetZpyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif
#if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON) && (F_DAS_SEND_BSD_ZPY_DATA_1 == F_DAS_ON))
    current_serl_pos += DAPM_BsdGetZpyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_CLIENT == F_DAS_ON)
    current_serl_pos += AVPW_GetPrkZpyData(&data[current_serl_pos], (buffer_size - current_serl_pos));
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON))
    current_serl_pos += CAFM_GetZipyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON))
    current_serl_pos += ADSM_GetZipyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    current_serl_pos += GetRutmZpyStream(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif

    struct DAPM_zpy_version_S zpy_version_data;

    /* Serialize subsystem version fingerprints (LSMS, OBJD, AVP, AVPW) */
#ifdef DAS_LSMS_HASH
    GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_LSMS_HASH), LOCAL_LSMS_TAG, "LSMS");
    current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#ifdef DAS_OBJD_HASH
    GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_OBJD_HASH), LOCAL_OBJD_TAG, "OBJD");
    current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
#ifdef DAS_AVP_HASH
    GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_AVP_HASH), LOCAL_AVP_TAG, "AVP");
    current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#ifdef DAS_AVPW_HASH
    GenerateVersionZpyData(&zpy_version_data, XSTR(DAS_AVPW_HASH), LOCAL_AVPW_TAG, "AVPW");
    current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_version_S(
            &data[current_serl_pos],
            buffer_size - current_serl_pos, &zpy_version_data);
#endif
#endif

    if (zpy_vin_data.is_valid)
    {
        current_serl_pos += SERL_DAP_EncodeStruct_DAPM_zpy_vin_S(
                &data[current_serl_pos],
                buffer_size - current_serl_pos, &zpy_vin_data);
    }

#if (A_DAS_ZIPY1_EXT_STREAM_SIZE > 0)
    current_serl_pos += XZIPY_AppendExternalZpyData(&data[current_serl_pos], buffer_size - current_serl_pos);
#endif

    PrepareZipyHeader(data, standard_zpy_msg_seq_cycle, current_serl_pos);

# ifdef ETHERNET_ENABLED
    /* now serialized buffer (serialized_buffer) can be send */
    if( current_serl_pos > 9U  )
    {
        ETHAPP_sendMsg((u8)XETHAPP_ZIPY_DATA_MSG_ID, data, (u16)current_serl_pos);
    }
# endif

    return current_serl_pos;
}
