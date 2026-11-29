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

/** \file oncd_pedestrian_detection.h
 * \ingroup ONCD
 * \brief ONCD Pedestrian Detection
 */

#ifndef I_ONCD_PEDESTRIAN_DETECTION_H
#define I_ONCD_PEDESTRIAN_DETECTION_H

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/

#include "oncd_dbg.h"
#include "oncd_loc.h"

/******************************************************************************/
/*                            Include other headers                           */
/****************************************************************************/
#include "casp_obj.h"
#include "casp_lne.h"
#include "casp_rat.h"

/**
 * \addtogroup ONCD
 * \{
 */

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*        Definition of exported types (typedef, enum, struct, union)         */
/******************************************************************************/
enum ONCD_vru_not_relev_reas_E
{
    ONCD_NR_RELEVANT = 0,
    ONCD_NR_CLASS = 1,
    ONCD_NR_TOO_FAR_X = 2,
    ONCD_NR_TOO_FAR_Y = 3,
    ONCD_NR_LANE = 4,
    ONCD_NR_TOT_VEL = 5,
    ONCD_NR_X_VEL = 6,
    ONCD_NR_Y_VEL = 7
};

struct ONCD_vru_info_S
{
    /**
    * 2d velocity vector in vehicle coordinate system with 2x2 covariance matrix
    */
    struct CASP_vel_with_covar_matrix_S vel_with_covar_matrix;
    /**
    *
    * Unit: Centimeters
    * Range: tbd - tbd
    */
    si16 y_pos_cm;
    /**
    *
    * Unit: Centimeters
    * Range: tbd - tbd
    */
    si16 x_pos_cm;
    /**
    *
    * Unit: Milliseconds
    * Range: 0 - tbd
    */
    u16 ttc_ms;
    /**
    * Motion type info of the VRU
    */
    enum CASP_motion_type_E speed_status;
    /**
    * classification of the VRU
    */
    enum CASP_classification_E object_classification;
    /**
    *
    * tracking id of ego and adjacent lane vulnerable road users
    * Range: 0 - tbd
    */
    u8 id;
    /**
    *
    */
    u8 num_cycles_until_output;
    /**
    *
    */
    u8 num_cycles_hold_output;
    /**
    *
    * Unit: Abstract
    * Range: 0 - 1
    */
    bool_T exists;
   
};

struct ONCD_vru_infos_S
{
    struct ONCD_vru_info_S reported_ego_lane_vru;
    struct ONCD_vru_info_S tentative_ego_lane_vru;
    struct ONCD_vru_info_S reported_left_lane_vru;
    struct ONCD_vru_info_S tentative_left_lane_vru;
    struct ONCD_vru_info_S reported_right_lane_vru;
    struct ONCD_vru_info_S tentative_right_lane_vru;
};

/******************************************************************************/
/*                Declaration of exported function prototypes                 */
/******************************************************************************/

/**
* \brief Determine the closest vulnerable road users in the ego and adjacent lanes and all the relevant info
*
* \param[in]  input                         ONCD input
* \param[in]  full_config                   ONCD configuration
* \param[in,out] stored_vru_infos    persistent info about detected vulnerable road users,
*                                               will be updated if there are changes in the detection
*/
void ONCD_DetectVrus(
    const struct ONCD_input_S *input,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_vru_infos_S *stored_vru_infos
    );

/**
* \brief Populate ONCD output from the vulnerable road user info
*
* \param[in]  stored_vru_infos    persistent info about detected vulnerable road users
* \param[out] oncoming_vehicle_info      ONCD output to be populated
*/
void ONCD_PopulateVruOutput(
    const struct ONCD_vru_infos_S *stored_vru_infos,
    struct CASP_vru_lane_info_S* vru_lane_info
    );

#ifdef XONCD_DBG_ENABLE
/**
* \brief Populate ONCD debug output from the vulnerable road user info
*
* \param[in]  stored_vru_infos   persistent info about detected vulnerable road users
* \param[in]  input                     ONCD input
* \param[in]  config                    ONCD configuration
* \param[out] oncd_dbg                  ONCD debug output to be populated
*/
void ONCD_PopulateVruDbgOutput(
    const struct ONCD_vru_infos_S *stored_vru_infos,
    const struct ONCD_input_S *input,
    const struct ONCD_full_config_S *full_config,
    struct ONCD_dbg_data_S *dbg
    );
#endif /* XONCD_DBG_ENABLE */

#ifdef __cplusplus
}
#endif

#endif /* I_ONCD_PEDESTRIAN_DETECTION_H */

/**
 * \}
 */
