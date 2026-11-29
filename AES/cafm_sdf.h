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
/*                                                                            */
/*      Source:         cafm_sdf.h                                            */
/*      Description:    SDF-Header for CAFM-configuration                     */
/*                                                                            */
/******************************************************************************/

/** \file cafm_sdf.h
 *
 * \ingroup cafm
 * \brief   CAFM configurations.
 *
 */
 
#ifndef I_CAFM_SDF_H
#define I_CAFM_SDF_H

/******************************************************************************/
/*                         Configuration check                                */
/******************************************************************************/
/* If runtime FI is off, then A_DAS_CAFS_RUTM_1 becomes undefined. So it is defined here */
#ifndef A_DAS_CAFS_RUTM_1
# define A_DAS_CAFS_RUTM_1 F_DAS_OFF
#endif


#ifdef XCAFS_DBG_ENABLE
# define XCAFM_DBG_ENABLE
# define XCOLT_DBG_ENABLE
# define XRCWM_DBG_ENABLE
# define XBRAD_DBG_ENABLE
# define XEBPL_DBG_ENABLE
# define XLCAM_DBG_ENABLE
# define XDOWM_DBG_ENABLE
# define XMOIS_DBG_ENABLE
# define XBSIS_DBG_ENABLE
# define XDGAF_DBG_ENABLE
#endif /* XCAFS_DBG_ENABLE */

/******************************************************************************/
/*                         CAFM-Configuration                                 */
/******************************************************************************/
#define XCOLT_ERRT    XCAFM_ERRT
#define XBRAD_ERRT    XCAFM_ERRT
#define XEBPL_ERRT    XCAFM_ERRT
#define XLCAM_ERRT    XCAFM_ERRT
#define XDOWM_ERRT    XCAFM_ERRT
#define XRCWM_ERRT    XCAFM_ERRT
#define XMOIS_ERRT    XCAFM_ERRT
#define XBSIS_ERRT    XCAFM_ERRT
#define XDGAF_ERRT    XCAFM_ERRT

#endif /* I_CAFM_SDF_H */

/******************************************************************************/
/*                                                                            */
/* END  Source:         cafm_sdf.h                                            */
/*                                                                            */
/******************************************************************************/
