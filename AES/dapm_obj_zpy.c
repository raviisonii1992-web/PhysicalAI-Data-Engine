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
#include "tmp_pdf.h"

#include "dapm_obj_zpy.h"
#include "dapm_obj.h"

#include "serl_dstd.h"

#include "serl_odo_odoc.h"

#if(F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# include "ooca.h"
# include "serl_odo_oocc.h"
# if (F_DAS_SWOF_1 == F_DAS_ON)
#  include "serl_odo_oocc_swof_nvm.h"
# endif
# if (F_DAS_WCCA_1 == F_DAS_ON)
#  include "serl_odo_oocc_wcca_nvm.h"
# endif
#endif

#if (F_DAS_VALEO_DGPS_1 == F_DAS_ON)
# include "serl_obj_dgps_ich.h"
#endif

#ifdef XOBJM_DBG_ENABLE
static bool_T record_zpy = FALSE;

void DAPM_ObjZpyRecordData(const bool_T record)
{
    record_zpy = record;
}
#else
static const bool_T record_zpy = TRUE;
#endif /* XOBJM_DBG_ENABLE */

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
static void SendOdocInput(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size,
    const struct ODOC_input_S* const odoc_in_zpy_data)
{
    *current_serl_pos += SERL_ODO_EncodeStruct_ODOC_input_S(
            &serialized_buffer[*current_serl_pos],
            serialized_buffer_size - *current_serl_pos, odoc_in_zpy_data);
}
#endif

#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
static void SendOdocExtInput(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size,
    const struct ODOC_ext_input_S* const odoc_ext_in_zpy_data)
{
    *current_serl_pos += SERL_ODO_EncodeStruct_ODOC_ext_input_S(
            &serialized_buffer[*current_serl_pos],
            serialized_buffer_size - *current_serl_pos, odoc_ext_in_zpy_data);
}
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
static void SendOdocOutput(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size,
    const struct ODOC_output_S* const odoc_out_zpy_data)
{
    *current_serl_pos += SERL_ODO_EncodeStruct_ODOC_output_S(
            &serialized_buffer[*current_serl_pos],
            serialized_buffer_size - *current_serl_pos, odoc_out_zpy_data);
}
#endif

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# if (F_DAS_SWOF_1 == F_DAS_ON)
static void SendNvmSwofData(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size,
    const struct OOCC_swof_nvm_data_S* const p_data_swof)
{
    *current_serl_pos += SERL_ODO_EncodeStruct_OOCC_swof_nvm_data_S(
            &serialized_buffer[*current_serl_pos],
            serialized_buffer_size - *current_serl_pos, p_data_swof);
}
# endif

# if (F_DAS_WCCA_1 == F_DAS_ON)
static void SendNvmWccaData(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size,
    const struct OOCC_wcca_nvm_data_S* const p_data_wcca)
{
    *current_serl_pos += SERL_ODO_EncodeStruct_OOCC_wcca_nvm_data_S(
            &serialized_buffer[*current_serl_pos],
            serialized_buffer_size - *current_serl_pos, p_data_wcca);
}
# endif
#endif

static void GenerateZpyOdotData(
    u8* const serialized_buffer,
    u32* const current_serl_pos,
    const u32 serialized_buffer_size)
{
#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
    if (TRUE == DAPM_ObjIsInExtOdomMode())
    {
        SendOdocExtInput(serialized_buffer,
                         current_serl_pos,
                         serialized_buffer_size,
                         DAPM_ObjGetOdomExtInput());
    }
    else
    {
        SendOdocInput(serialized_buffer,
                      current_serl_pos,
                      serialized_buffer_size,
                      DAPM_ObjGetOriginalOdomIntInput());
    }
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    SendOdocInput(serialized_buffer,
                  current_serl_pos,
                  serialized_buffer_size,
                  DAPM_ObjGetOriginalOdomIntInput());
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    SendOdocExtInput(serialized_buffer,
                     current_serl_pos,
                     serialized_buffer_size,
                     DAPM_ObjGetOdomExtInput());
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    SendOdocOutput(serialized_buffer,
                   current_serl_pos,
                   serialized_buffer_size,
                   DAPM_ObjGetOdomOutput());
#endif

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# if (F_DAS_SWOF_1 == F_DAS_ON)
    struct OOCC_swof_nvm_data_S nvm_swof_data;

    OOCA_GetNvmWriteSwofData(&nvm_swof_data);

    SendNvmSwofData(serialized_buffer,
                    current_serl_pos,
                    serialized_buffer_size,
                    &nvm_swof_data);
# endif

# if (F_DAS_WCCA_1 == F_DAS_ON)
    struct OOCC_wcca_nvm_data_S nvm_wcca_data;

    OOCA_GetNvmWriteWccaData(&nvm_wcca_data);

    SendNvmWccaData(serialized_buffer,
                    current_serl_pos,
                    serialized_buffer_size,
                    &nvm_wcca_data);
# endif
#endif
}

/******************************************************************************/
/*                  Definition of exported module functions                   */
/******************************************************************************/
void DAPM_ObjRecordZpySensorInput(const bool_T record)
{
    OBJM_ZpyRecordSensorInput(record);
}

u32 DAPM_ObjGetZpyData(u8* const zpy_buffer, const u32 zpy_buffer_size)
{
    u32 current_serl_pos = 0;

    if (record_zpy == TRUE)
    {
        GenerateZpyOdotData(zpy_buffer,
                            &current_serl_pos,
                            zpy_buffer_size);

        current_serl_pos += OBJM_ZpyGetData(&zpy_buffer[current_serl_pos], zpy_buffer_size - current_serl_pos);

#if (F_DAS_VALEO_DGPS_1 == F_DAS_ON)
        /* Add the GPS data here */
        {
            struct DGPS_ich_buffer_S dgps_buffer;

            _DISABLE_INTERRUPTS();
            DGPS_IchPopGetDataToSend(&dgps_buffer);
            _ENABLE_INTERRUPTS();

            current_serl_pos += SERL_OBJ_EncodeStruct_DGPS_ich_buffer_S(
                    &zpy_buffer[current_serl_pos],
                     zpy_buffer_size - current_serl_pos, &dgps_buffer);
        }
#endif
    }

    return current_serl_pos;
}
