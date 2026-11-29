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

#ifndef I_ZIPY_H
#define I_ZIPY_H

#include "dstdint.h"
#include "tmp_pdf.h"

#if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON))
#  include "dapm_uls_zpy.h"
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON))
#  include "dapm_obj_zpy.h"
#endif
#if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON))
#  include "dapm_bsd_zpy.h"
#endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)) || \
    ((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON))
#  include "dapm_lsm_zpy.h"
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON))
#  include "cafm_zpy.h"
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON))
#  include "adsm_serl_gen.h"
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
# include "serl_obj_data_ids.h"
# include "rutm_zpy.h"
#endif

#include "serl_dap_data_ids.h"
#include "serl_dap_dapm_zpy.h"

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_CLIENT == F_DAS_ON)
#include "serl_avp_data_ids.h"
#endif // (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_CLIENT == F_DAS_ON)

#ifdef __cplusplus
extern "C"
{
#endif

/* In FUN deployment, SPOC is always ON. Otherwise SPOC is on if FUN/MAP is not required and is a ULS only system */
#if ((F_DPL_DAS_FUN == F_DAS_ON) || \
     ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_FUN_1 != F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 != F_DAS_ON)))
# define DAPM_ZPY_SPOC_ENABLE
#endif
/* Number of version packets sent in the ZPY stream:
 * - With AVP enabled: 4 packets (LSMS, OBJD, AVP, AVPW)
 * - Otherwise: 2 packets (LSMS, OBJD) */
#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
# define DAPM_ZPY_VERSION_PACKETS 4U
#else
# define DAPM_ZPY_VERSION_PACKETS 2U
#endif

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
struct ZIPY_stream_20ms_S
{
    u8 data[9U +
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON))
            ADSM_ZPY_20_STREAM_SIZE +
#endif   
            (DAPM_ZPY_VERSION_PACKETS * SERL_DAP_DAPM_ZPY_VERSION_S_SIZE)
    ];
};
#endif
struct ZIPY_stream_S
{
    u8 data[9U +
#ifdef DAPM_ZPY_SPOC_ENABLE
                             A_DAS_ZIPY1_SPOC_SIZE +
#endif
#  if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON))
#    ifndef ETHERNET_ENABLED
                             DAPM_ULS_ZPY_STREAM_SIZE +
#    endif /* ETHERNET_ENABLED */
#  endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))
                             DAPM_FUN_ZPY_STREAM_SIZE +
#endif
#  if ((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON))
                             DAPM_VCT_ZPY_STREAM_SIZE +
#  endif
#  if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_SEND_BSD_ZPY_DATA_1 == F_DAS_ON))
                             DAPM_BSD_ZPY_STREAM_SIZE +
#  endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON))
                             DAPM_OBJ_ZPY_STREAM_SIZE +
#endif
#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_CLIENT == F_DAS_ON)
                            SERL_AVP_AVPW_PRK_ZPY_DATA_S_SIZE +
#endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON))
                             CAFM_ZPY_STREAM_SIZE +
#endif
#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON))
                             ADSM_ZPY_40_STREAM_SIZE +
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
                             SERL_DAP_RUTM_ZPY_DATA_S_SIZE +
#endif
                             (DAPM_ZPY_VERSION_PACKETS * SERL_DAP_DAPM_ZPY_VERSION_S_SIZE) +
                             SERL_DAP_DAPM_ZPY_VIN_S_SIZE +
#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
                             A_DAS_ZIPY1_EXT_STREAM_SIZE +
#endif
                             0U ];
};

#if (A_DAS_ZIPY1_EXT_STREAM_SIZE > 0)
extern u32 XZIPY_AppendExternalZpyData(u8* const data, const u32 buffer_size);
#endif

#define ZIPY_STREAM_MAX_SIZE (sizeof(struct ZIPY_stream_S))

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
#define ZIPY_20ms_STREAM_MAX_SIZE (sizeof(struct ZIPY_stream_20ms_S))
#endif

void ZIPY_SetVinInfo(struct DAPM_zpy_vin_S* zpy_vin);

#ifdef __cplusplus
}
#endif

#endif /* I_ZIPY_H */
