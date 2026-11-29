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

#ifndef I_RUTM_ZPY_H
#define I_RUTM_ZPY_H

#include "dstdint.h"

#include "dapm_sdf.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*******************************************************************************************/
/* Definition of exported symbolic constants                                               */
/*******************************************************************************************/

#define RUTM_ZPY_NUM_NAME_CHAR    8

/*******************************************************************************************/
/* Definition of exported types (typedef, enum, struct, union)                             */
/*******************************************************************************************/

#if (defined(XODOM_DBG_ENABLE) || defined(SERL_GENERATOR_RUN) || (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_OFF))
/* DASTE needs a bigger value to cope with traces from different FI configs. */
# define RUTM_ZPY_NUM_MODULES    100
#else
/**
 * Module runtime info.
 */
struct zpy_rtm_module_data_S
{
    /**
     * Current module runtime in us.
     */
    enum XRUTM_runtime_jobs_E runtime_macro;
    /**
     * Module name.
     */
    u8 name[RUTM_ZPY_NUM_NAME_CHAR];
};

/* These are not handled by serl, so it is disabled during serl generation */
static const struct zpy_rtm_module_data_S zpy_rtm_module_group[] =
{
#  if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
    {XRUTM_ZPY1_RUNTIME,             "zipy1"  },
#  endif
#  if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    {XRUTM_ZPY2_RUNTIME,             "zipy2"  },
#  endif

# if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
    /** runtime of DAPM_ULS */
    {XRUTM_DAPM_ULS_RUNTIME,         "dapmUls"},
    /** runtime of DAPM_ULA */
    {XRUTM_DAPM_ULA_RUNTIME,         "dapmUla"},
    /** runtime of ULSD driver */
    {XRUTM_DAPM_10MS_PRIO_1_RUNTIME, "ulsHp10"},
    /** runtime of ULSD */
    {XRUTM_ULSM_RUNTIME,             "ulsm"   },
    /** runtime of ULFX */
    {XRUTM_ULFM_RUNTIME,             "ulfm"   },
#  if (F_DAS_DIDH_ULS_1 == F_DAS_ON)
    /** runtime of DIDH_ULS */
    {XRUTM_DIDH_ULS_RUNTIME,         "didhUls"},
#  endif
    {XRUTM_DIUS_DEB_RUNTIME,         "diusDeb"},
    {XRUTM_DIUS_CYC_RUNTIME,         "diusCyc"},
    {XRUTM_DIUS_UPD_RUNTIME,         "diusUpd"},
    {XRUTM_DIUS_PRO_RUNTIME,         "diusPro"},
    {XRUTM_USFM_PRO_RUNTIME,         "usfmPro"},
    {XRUTM_USFM_UPD_RUNTIME,         "usfmDeb"},
# endif /* ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)) */

# if (F_DPL_DAS_FUN == F_DAS_ON)
    /** runtime of DAPM_OBJ */
    {XRUTM_DAPM_OBJ_RUNTIME,         "dapmObj"},

    /** runtime of ODOT (executed in DAPM_FUN context) + OOCA */
    {XRUTM_ODOM_RUNTIME,             "odom"   },

    /** runtime of SENSOR_INPUTS */
    {XRUTM_RUNTIME_SENSOR_INPUT,     "sensInp"},

#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    /** runtime of OBJD */
    {XRUTM_OBJM_RUNTIME,             "objd"   },

#  if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    /** runtime of FUSP */
    {XRUTM_RUNTIME_FUSP_UPDATE,      "fusp"   },
#  endif /* (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON) */

#  if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    /** runtime of UFSP */
    {XRUTM_RUNTIME_UFSP_UPDATE,      "ufsp"   },
#  endif /* (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON) */

#  if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON)
    /** runtime of PCLU */
    {XRUTM_RUNTIME_PCLU_UPDATE,      "pclu"   },
#  endif /* (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON) */

#  if (F_DAS_MAP_FREESPACE_GRID_1 == F_DAS_ON)
    /** runtime of FSGM */
    {XRUTM_RUNTIME_FSGM_UPDATE,      "fsgm"   },
#  endif /* (F_DAS_MAP_FREESPACE_GRID_1 == F_DAS_ON) */

#  if (F_DAS_KOOL_1 == F_DAS_ON)
    /** runtime of KOOL */
    {XRUTM_RUNTIME_KOOL_ODOM_UPDATE, "kool"   },
#  endif /* (F_DAS_KOOL_1 == F_DAS_ON) */

#  if (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
    /** runtime of CAML */
    {XRUTM_RUNTIME_CAML_UPDATE,      "caml"   },
#  endif /* (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON) */

#  if (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON)
    /** runtime of ROME */
    {XRUTM_RUNTIME_ROME_UPDATE,      "rome"   },
#  endif /* (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON) */

#  if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    /** runtime of OOPS */
    {XRUTM_RUNTIME_OOPS_UPDATE,      "oops"   },
#  endif /* (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON) */

#  if (F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON)
    /** runtime of TREX */
    {XRUTM_RUNTIME_TREX_UPDATE,      "trex"   },
#  endif /* (F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON) */

#  if (F_DAS_MAP_BOUNDARY_FUSION_1 == F_DAS_ON)
    /** runtime of BOFU_1 */
    {XRUTM_RUNTIME_BOFU_UPDATE,      "bofu"   },
#  endif /* (F_DAS_MAP_BOUNDARY_FUSION_1 == F_DAS_ON) */

#  if (F_DAS_MAP_BOUNDARY_FUSION_2 == F_DAS_ON)
    /** runtime of BOFU_2 */
    {XRUTM_RUNTIME_BOFU02_UPDATE,    "bofu02"   },
#  endif /* (F_DAS_MAP_BOUNDARY_FUSION_2 == F_DAS_ON) */

#  if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
    /** runtime of LSPP */
    {XRUTM_RUNTIME_LSPP_UPDATE,      "lspp"   },
#  endif /* (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON) */

#  if (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON)
    /** runtime of NTOL */
    {XRUTM_RUNTIME_NTOL_UPDATE,      "ntol"   },
#  endif /* (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON) */

#  if (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON)
    /** runtime of FUSD */
    {XRUTM_RUNTIME_FUSD_UPDATE,      "fusd"   },
#  endif /* (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON) */

#  if ((F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON) && (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON))
    {XRUTM_RUNTIME_TOOR_UPDATE,      "toor"   },
#  endif /* ((F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON) && (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON)) */

#  if (F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON)
    /** runtime of SCAR */
    {XRUTM_RUNTIME_SCAR_UPDATE,      "scar"   },
#  endif /* (F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON) */
#  endif /* (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

#  if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    /** runtime of ADSP 40 ms task*/
    {XRUTM_ADSM_40MS_RUNTIME,        "adsp40" },
    /** runtime of ADSP 20 ms task */
    {XRUTM_ADSM_20MS_RUNTIME,        "adsp20" },
#  endif
#  if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    /** runtime of CAFS */
    {XRUTM_CAFM_RUNTIME,             "cafs"   },
#    if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
    {XRUTM_RUNTIME_COLT_UPDATE,      "colt"   },
    {XRUTM_RUNTIME_EBPL_UPDATE,      "ebpl"   },
    {XRUTM_RUNTIME_LCAS_UPDATE,      "lcas"   },
    {XRUTM_RUNTIME_DOWS_UPDATE,      "dows"   },
#    endif /* (A_DAS_CAFS_RUTM_1 == F_DAS_ON) */
#  endif
#  if (F_DAS_FUN_1 == F_DAS_ON)
    /** runtime of DAPM_FUN */
    {XRUTM_DAPM_FUN_RUNTIME,         "dapmFun"},
#   if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    /** runtime of TANG */
    {XRUTM_TANM_RUNTIME,             "tanm"   },
#   endif
    /** runtime of FILA */
    {XRUTM_FILM_RUNTIME,             "fila"   },
#  if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    {XRUTM_RUNTIME_EFEX,             "efex"   },
#  endif
    /** runtime of VDIL */
    {XRUTM_VDIM_RUNTIME,             "vdil"   },
    /** runtime of SECT */
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    {XRUTM_SECT_RUNTIME,             "sect"   },
#  endif
    /** runtime of TCDW */
#  if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    {XRUTM_TCDW_RUNTIME,             "tcdw"   },
#  endif

    /** runtime of COLA */
    {XRUTM_COLM_RUNTIME,             "cola"   },
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    /** runtime of PFLW */
    {XRUTM_PFLM_RUNTIME,             "pflw"   },
#endif
    /** runtime of MOPL */
    {XRUTM_MOPM_RUNTIME,             "mopl"   },
#   if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    {XRUTM_GMPM_RUNTIME,             "gmps"   },
#   endif
#   if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    {XRUTM_VTRM_RUNTIME,             "vtrm"   },
#   endif
    /** runtime of HMIH */
#   if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    {XRUTM_HMIH_RUNTIME,             "hmih"   },
#   if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    {XRUTM_MPVH_RUNTIME,             "mpvh"   },
#   endif
#   if (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON)
    {XRUTM_VOCL_RUNTIME,             "vocl"   },
#   endif
#   if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    {XRUTM_PSVH_RUNTIME,             "psvh"   },
#   endif
#   if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    {XRUTM_WPVH_RUNTIME,             "wpvh"   },
#   endif
#   endif /* (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON) */
    /** runtime of LFSH */
#   if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    {XRUTM_LFSH_RUNTIME,             "lfsh"   },
#   endif
    /** runtime of DIDH_FUN */
    {XRUTM_DIDH_FUN_RUNTIME,         "didhFun"},
#  endif /* (F_DAS_FUN_1 == F_DAS_ON) */
# endif /* (F_DPL_DAS_FUN == F_DAS_ON) */

# if (F_DPL_DAS_VCT == F_DAS_ON)
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    /** runtime of DAPM_VCT */
    {XRUTM_DAPM_VCT_RUNTIME,         "dapmVct"},
    /** runtime of VCTL */
    {XRUTM_VCTM_RUNTIME,             "vctl"   },
    /** runtime of DIDH_VCT */
    {XRUTM_DIDH_VCT_RUNTIME,         "didhVct"},
#  endif /* (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */
# endif /* (F_DPL_DAS_VCT == F_DAS_ON) */

# if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON))
     /** runtime of DAPM_DSF */
    {XRUTM_DAPM_BSD_RUNTIME,         "dapmBsd"},
    /** runtime of DSFE03 */
    {XRUTM_DSFM_RUNTIME,             "dsfm"   },
# endif /* ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)) */

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
    /* Runtime of the DAS 40 ms task (TREX + TOOR) that runs on the second core. */
    {XRUTM_DAS_40MS_CORE2_RUNTIME,   "das40C2"  },
    /* Time spent idling by core2 waiting for the signal from core1 to start */
    {XRUTM_DAS_CORE2_START_WAIT,     "c2StWt"  },
    /* Time spent idling by core1 waiting core2 to finish */
    {XRUTM_DAS_CORE1_END_WAIT,       "c1EnWt"  },

    {XRUTM_DAPM_FUN_CORE2_START_WAIT,     "DC2StWt"  },
    {XRUTM_DAPM_FUN_CORE1_END_WAIT,       "DC1EnWt"  },
#endif

    /* Runtime of the DAS 40 ms task (FUN + MAP). ULS is also sometimes in this block. */
    {XRUTM_DAS_40MS_RUNTIME,         "das40"  },
    /* Runtime of the DAS 20 ms task (VCT - VCTL and part of ADSP) */
    {XRUTM_DAS_20MS_RUNTIME,         "das20"  },
    /* Runtime of the DAS 10 ms task (ULS & BSD). Not valid in all integrations*/
    {XRUTM_DAS_10MS_RUNTIME,         "das10"  }

};

# define RUTM_ZPY_NUM_MODULES (sizeof(zpy_rtm_module_group)/sizeof(zpy_rtm_module_group[0]))
#endif

/**
 * Module runtime info.
 */
struct RUTM_zpy_module_S
{
    /**
     * Module name.
     */
    u8 name[RUTM_ZPY_NUM_NAME_CHAR];
    /**
     * Current module runtime in us.
     */
    u32 runtime_us;
};

/**
 * Array of module runtime info.
 */
struct RUTM_zpy_data_S
{
    /**
     * Array of current runtime for modules in module_group. The size of the array is "num_modules". The maximum size is defined by
     * OBJC_CAM_MAX_NUM_PTS_PER_FEAT.
     */
    struct RUTM_zpy_module_S modules[RUTM_ZPY_NUM_MODULES];
    /**
     * Number of elements the array contains.
     */
    u8 num_modules;
    /**
     * Maximum number of allocated members in data array.
     */
    u8 max_num_modules;
};


/*******************************************************************************************/
/* Declaration of exported variables                                                       */
/*******************************************************************************************/

/*******************************************************************************************/
/* Declaration of exported constant data                                                   */
/*******************************************************************************************/

/*******************************************************************************************/
/* Declaration of exported function prototypes                                             */
/*******************************************************************************************/

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_RUTM_ZPY_H */
