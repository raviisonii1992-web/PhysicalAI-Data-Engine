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

/** \file DAPM_FIL.C
 *
 * Service functions of DAPM.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Thorsten Seifert, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

/******************************************************************************/
/*              Include of common and project definitions header              */
/******************************************************************************/
#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "tmp_pdf.h"

#ifndef I_DAPM_SDF_H
#   error dapm_sdf.h must be included in tmp_pdf.h
#endif

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "dapm_s_l.h"
#include "dapm_svc.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  include "errt.h"
#endif

#include "mtli.h"
#include "odoc_str.h"
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  include "objc.h"
#endif
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/* SM_DAPM_outside_temperature_deg_Valid */
#define  LOC_OUTSIDE_TEMP_DEG_MIN -60
#define  LOC_OUTSIDE_TEMP_DEG_MAX 120

/* DAPM_ULS_I38 - SM_74 - position and the angle of the sensor */
#define LOC_SEN_MIN_POS_X SI16_MIN
#define LOC_SEN_MAX_POS_X SI16_MAX
#define LOC_SEN_MIN_POS_Y SI16_MIN
#define LOC_SEN_MAX_POS_Y SI16_MAX
#define LOC_SEN_MIN_ANG 0
#define LOC_SEN_MAX_ANG U16_MAX

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if (F_DAS_ULS_1 == F_DAS_ON)
static u8 GetConfiguredSensors(struct DAPM_svc_us_sensor_S *p_sensor_cfg);
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
static u8 GetConfiguredDoorSensors(struct DAPM_svc_us_sensor_S *p_sensor_cfg);
#  endif
static bool_T IsSensorConfigured(const struct DAPM_svc_us_sensor_S *p_sensor_cfg);
static bool_T IsSensorConfigIdentical(const struct DAPM_svc_us_sensor_S *p_sensor_cfg_1,
                                      const struct DAPM_svc_us_sensor_S *p_sensor_cfg_2);
static enum CAPP_spatial_alloc_E GetSensorSpatialAllocation( enum DAPM_sensor_group_cfg_id_E group_id, u8 temp_idx);
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */



/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

#if (F_DAS_ULS_1 == F_DAS_ON)
/**
 * returns the number of configured sensors.
 *
 * \return the number of configured sensors.
 */
static u8 GetConfiguredSensors(struct DAPM_svc_us_sensor_S *p_sensor_cfg)
{
    u8 temp_number_of_sensors = 0;
    bool_T sensor_identic = FALSE;

    if (p_sensor_cfg != NULL)
    {

        /* 1.) Get number of sensors */
        if (IsSensorConfigured(&p_sensor_cfg[0]) != FALSE)
        {
            /* 8 channel */
            temp_number_of_sensors = 8;

        }
        else if (IsSensorConfigured(&p_sensor_cfg[1]) != FALSE)
        {
            /* 6 channel */
            temp_number_of_sensors = 6;

        }
        else if (IsSensorConfigured(&p_sensor_cfg[2]) != FALSE)
        {
            /* 4 channel */
            temp_number_of_sensors = 4;
        }
        else if (IsSensorConfigured(&p_sensor_cfg[3]) != FALSE)
        {
            /* 2 channel */
            temp_number_of_sensors = 2;
        }
        else
        {
            temp_number_of_sensors = 0;
        }

#if (F_DAS_DDP_1 != F_DAS_ON)
        /* check if the inner sensors are identical and decrease number to odd number */
        sensor_identic = IsSensorConfigIdentical(&p_sensor_cfg[3], &p_sensor_cfg[4]);

        if ((temp_number_of_sensors != 0) && (sensor_identic != FALSE))
        {
            /* decrease channel number */
            temp_number_of_sensors--;
        }
#endif


        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
        if (temp_number_of_sensors <= DAPM_MAX_SUPP_SENSORS_PER_SIDE)
        DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
        {
            /* 2.) sort the sensor configurations (depends on number of sensors) */
            switch (temp_number_of_sensors)
            {
            case 8:
                /* do nothing */
                break;
            case 7:
                p_sensor_cfg[4] = p_sensor_cfg[5];
                p_sensor_cfg[5] = p_sensor_cfg[6];
                p_sensor_cfg[6] = p_sensor_cfg[7];
                break;
            case 6:
                p_sensor_cfg[0] = p_sensor_cfg[1];
                p_sensor_cfg[1] = p_sensor_cfg[2];
                p_sensor_cfg[2] = p_sensor_cfg[3];
                p_sensor_cfg[3] = p_sensor_cfg[4];
                p_sensor_cfg[4] = p_sensor_cfg[5];
                p_sensor_cfg[5] = p_sensor_cfg[6];
                break;
            case 5:
                p_sensor_cfg[0] = p_sensor_cfg[1];
                p_sensor_cfg[1] = p_sensor_cfg[2];
                p_sensor_cfg[2] = p_sensor_cfg[3];
                p_sensor_cfg[3] = p_sensor_cfg[5];
                p_sensor_cfg[4] = p_sensor_cfg[6];
                break;
            case 4:
                p_sensor_cfg[0] = p_sensor_cfg[2];
                p_sensor_cfg[1] = p_sensor_cfg[3];
                p_sensor_cfg[2] = p_sensor_cfg[4];
                p_sensor_cfg[3] = p_sensor_cfg[5];
                break;
            case 3:
                p_sensor_cfg[0] = p_sensor_cfg[2];
                p_sensor_cfg[1] = p_sensor_cfg[3];
                p_sensor_cfg[2] = p_sensor_cfg[5];
                break;
            case 2:
                p_sensor_cfg[0] = p_sensor_cfg[3];
                p_sensor_cfg[1] = p_sensor_cfg[4];
                break;
            case 1:
                p_sensor_cfg[0] = p_sensor_cfg[3];
                /* no supported  configuration */
                XDAPM_ASSERT(FALSE);
                break;
            case 0:
                /* do nothing */
                break;
            /* This case is not reachable */
            DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
            default:
            DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
                /* not valid / not supported number of sensors */
                XDAPM_ASSERT(FALSE);
                break;
            }
        }
        else
        {
            /* invalid number of sensors was computed */
            XDAPM_ASSERT(FALSE);
        }
    }

    return temp_number_of_sensors;

}

#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
/**
 * returns the number of configured sensors.
 *
 * \return the number of configured sensors.
 */
static u8 GetConfiguredDoorSensors(struct DAPM_svc_us_sensor_S *p_sensor_cfg)
{
    u8 temp_number_of_sensors = 0;
    bool_T sensor_identic = FALSE;

    if (p_sensor_cfg != NULL)
    {

        /* 1.) Get number of sensors */
        if (IsSensorConfigured(&p_sensor_cfg[5]) != FALSE)
        {
            /* 6 channel */
            temp_number_of_sensors = 6;

        }
        else if (IsSensorConfigured(&p_sensor_cfg[0]) != FALSE)
        {
            /* 5 channel */
            temp_number_of_sensors = 5;

        }
        else if (IsSensorConfigured(&p_sensor_cfg[4]) != FALSE)
        {
            /* 4 channel */
            temp_number_of_sensors = 4;
        }
        else if (IsSensorConfigured(&p_sensor_cfg[1]) != FALSE)
        {
            /* 3 channel */
            temp_number_of_sensors = 3;
        }
        else if (IsSensorConfigured(&p_sensor_cfg[3]) != FALSE)
        {
            /* 2 channel */
            temp_number_of_sensors = 2;
        }
        else if (IsSensorConfigured(&p_sensor_cfg[2]) != FALSE)
        {
            /* 1 channel */
            temp_number_of_sensors = 1;
        }
        else
        {
            temp_number_of_sensors = 0;
        }

        if (temp_number_of_sensors <= DAPM_MAX_DOOR_SENSORS_PER_SIDE)
        {
            /* 2.) sort the sensor configurations (depends on number of sensors) */
            switch (temp_number_of_sensors)
            {
            case 6:
                /* do nothing */
                break;
            case 5:
                /* do nothing */
                break;
            case 4:
                p_sensor_cfg[0] = p_sensor_cfg[1];
                p_sensor_cfg[1] = p_sensor_cfg[2];
                p_sensor_cfg[2] = p_sensor_cfg[3];
                p_sensor_cfg[3] = p_sensor_cfg[4];
                break;
            case 3:
                p_sensor_cfg[0] = p_sensor_cfg[1];
                p_sensor_cfg[1] = p_sensor_cfg[2];
                p_sensor_cfg[2] = p_sensor_cfg[3];
                break;
            case 2:
                p_sensor_cfg[0] = p_sensor_cfg[2];
                p_sensor_cfg[1] = p_sensor_cfg[3];
                break;
            case 1:
                p_sensor_cfg[0] = p_sensor_cfg[2];
                /* no supported  configuration */
                XDAPM_ASSERT(FALSE);
                break;
            case 0:
                /* do nothing */
                break;
            default:
                /* not valid / not supported number of sensors */
                XDAPM_ASSERT(FALSE);
                break;
            }
        }
        else
        {
            /* invalid number of sensors was computed */
            XDAPM_ASSERT(FALSE);
        }
    }

    return temp_number_of_sensors;

}
#  endif /* #if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6) */

/**
 * indicates if a sensor configuration is valid.
 * \param[in] p_sensor_cfg the pointer to the sensor configuration.
 *
 * \return \li \c TRUE if the sensor configuration is valid, \li \c FALSE otherwise.
 */
static bool_T IsSensorConfigured(const struct DAPM_svc_us_sensor_S *p_sensor_cfg)
{
    bool_T ret_value = TRUE;
    XDAPM_ASSERT(p_sensor_cfg != NULL);
    if ((p_sensor_cfg->pose.p.x == 0)               && (p_sensor_cfg->pose.p.y == 0)               &&
        (p_sensor_cfg->pose.ang_u16f == 0)          && (p_sensor_cfg->height_cm == 0)              &&
        (p_sensor_cfg->type == 0))
    {
        ret_value = FALSE;
    }
    return ret_value;
}

/**
 * indicates if two given sensor configurations are identical.
 * \param[in] p_sensor_cfg1 the pointer to the first sensor configuration to compare.
 * \param[in] p_sensor_cfg2 the pointer to the second sensor configuration to compare.
 *
 * \return \li \c TRUE if sensor configurations are identical, \li \c FALSE otherwise.
 */
static bool_T IsSensorConfigIdentical(const struct DAPM_svc_us_sensor_S *p_sensor_cfg_1,
                                      const struct DAPM_svc_us_sensor_S *p_sensor_cfg_2)
{
    bool_T ret_value = FALSE;
    XDAPM_ASSERT(p_sensor_cfg_1 != NULL);
    XDAPM_ASSERT(p_sensor_cfg_2 != NULL);
    if ((p_sensor_cfg_1->pose.p.x               == p_sensor_cfg_2->pose.p.x)               &&
        (p_sensor_cfg_1->pose.p.y               == p_sensor_cfg_2->pose.p.y)               &&
        (p_sensor_cfg_1->pose.ang_u16f          == p_sensor_cfg_2->pose.ang_u16f)          &&
        (p_sensor_cfg_1->height_cm              == p_sensor_cfg_2->height_cm)              &&
        (p_sensor_cfg_1->type                   == p_sensor_cfg_2->type))
    {
        ret_value = TRUE;
    }
    return ret_value;
}
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */

/**
 * converts a CAPP error code to the corresponding DAPM error code.
 * \param[in] capp_error CAPP error code to be converted.
 *
 * \return the corresponding DAPM-error code.
 */


#if (F_DAS_ULS_1 == F_DAS_ON)
/**
 * returns the spatial allocation for a given sensor specified by its group-id (0=front, 1=rear) and its index
 * within the group.
 * \param[in] group_id specifies the group id \li 0 - front sensor group, \li 1 - rear sensor group.
 * \param[in] temp_idx specifies the sensor index within the given group.
 * \return the spatial allocation of the given sensor.
 */
static enum CAPP_spatial_alloc_E GetSensorSpatialAllocation(enum DAPM_sensor_group_cfg_id_E group_id, u8 temp_idx)
{
    enum CAPP_spatial_alloc_E sensor_spatial_allocation = CAPP_SPA_UNKNOWN;

    switch(group_id)
    {
    case DAPM_SENSOR_GROUP_CFG_FRONT_ID:
        switch(temp_idx)
        {
        case 0:
            sensor_spatial_allocation = CAPP_SPA_LEFT;
            break;
        case 1:
            sensor_spatial_allocation = CAPP_SPA_FRONT_LEFT;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            sensor_spatial_allocation = CAPP_SPA_FRONT;
            break;
        case 6:
            sensor_spatial_allocation = CAPP_SPA_FRONT_RIGHT;
            break;
        case 7:
            sensor_spatial_allocation = CAPP_SPA_RIGHT;
            break;
        default:
            XDAPM_ASSERT(FALSE);
            break;
        }
        break;
    case DAPM_SENSOR_GROUP_CFG_REAR_ID:
        switch(temp_idx)
        {
        case 0:
            sensor_spatial_allocation = CAPP_SPA_RIGHT;
            break;
        case 1:
            sensor_spatial_allocation = CAPP_SPA_REAR_RIGHT;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            sensor_spatial_allocation = CAPP_SPA_REAR;
            break;
        case 6:
            sensor_spatial_allocation = CAPP_SPA_REAR_LEFT;
            break;
        case 7:
            sensor_spatial_allocation = CAPP_SPA_LEFT;
            break;
        default:
            XDAPM_ASSERT(FALSE);
            break;
        }
        break;
    default:
        XDAPM_ASSERT(FALSE);
        break;
    }

    return sensor_spatial_allocation;
}
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
#if (F_DAS_ULS_1 == F_DAS_ON)
/**
 * fills the sensor-configuration array with data from the DAPM-config and returns the number of configured sensors
 *
 * \param[out] p_sensor_cfg a pointer to a buffer to be filled with the DAPM internal sensor configuration.
 * \param[in] p_dapm_cfg a pointer to a buffer to holding the external DAPM sensor configuration.
 * \param[in] group_id specifies the group id \li 0 - front sensor group, \li 1 - rear sensor group.
 * \return number of configured sensors of the given group
 * requirement    SwHLDesign_DAS_8449
 */
u8 DAPM_SvcGetSensorCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id)
{
    u8 ret_value = 0;
    u8 idx_dapm;
    u8 temp_idx;

    XDAPM_ASSERT(p_sensor_cfg != NULL);
    XDAPM_ASSERT(p_dapm_cfg != NULL);

    /* DAPM-Configuration parameters: RSR [0] / ROR [1] / RIR [2] / FSR [0] / FOR [1] / FIR [2] are configured */
    /* The sub-Modules need the Sensor-Configuration in the order: */
    /* RSR [0] / ROR [1] / RIR [2] / RIL [3] / ROL [4] / RSL [5] (this is the example for 6 sensors) */
    /* FSL [0] / FOL [1] / FIL [2] / FIR [3] / FOR [4] / FSR [5] (this is the example for 6 sensors) */
    /* For the left side the parameters of the right side are mirrored */

    /* 1.) Fill the sensor-config array with the configuration data, only */
    /*     equal max sensor numbers are supported */
    XDAPM_ASSERT(((DAPM_MAX_SUPP_SENSORS_PER_SIDE % 2) == 0));

    for (temp_idx = 0; temp_idx < DAPM_MAX_SUPP_SENSORS_PER_SIDE; temp_idx++)
    {
        if (((temp_idx < (DAPM_MAX_SUPP_SENSORS_PER_SIDE / 2)) && (group_id == DAPM_SENSOR_GROUP_CFG_REAR_ID)) ||
            ((temp_idx >= (DAPM_MAX_SUPP_SENSORS_PER_SIDE / 2)) && (group_id == DAPM_SENSOR_GROUP_CFG_FRONT_ID)))
        {
            if (group_id == DAPM_SENSOR_GROUP_CFG_REAR_ID)
            {
                /* right side => no mirror of y and angle / index equal to dapm-index */
                idx_dapm = temp_idx;
            }
            else
            {
                /* right side => no mirror of y and angle / index different from dapm-index */
                idx_dapm = DAPM_MAX_SUPP_SENSORS_PER_SIDE - (temp_idx + 1);
            }
            p_sensor_cfg[temp_idx].pose.p.y = p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].pose_p_y_mm;
            p_sensor_cfg[temp_idx].pose.ang_u16f =
                p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].ang_u16f;
        }
        else
        {
            if (group_id == DAPM_SENSOR_GROUP_CFG_REAR_ID)
            {
                /* left side => mirror y and angle / index different from dapm-index */
                idx_dapm = DAPM_MAX_SUPP_SENSORS_PER_SIDE - (temp_idx + 1);
            }
            else
            {
                /* left side => mirror y and angle / index equal to dapm-index */
                idx_dapm = temp_idx;
            }
            p_sensor_cfg[temp_idx].pose.p.y =
                (si16)-p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].pose_p_y_mm;
            p_sensor_cfg[temp_idx].pose.ang_u16f =
                MTLI_NegateAngU16(p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].ang_u16f);

        }
        p_sensor_cfg[temp_idx].spatial_alloc = GetSensorSpatialAllocation(group_id, temp_idx);
        p_sensor_cfg[temp_idx].height_cm = p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].height_cm;
        p_sensor_cfg[temp_idx].pose.p.x = p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].pose_p_x_mm;
        p_sensor_cfg[temp_idx].type = p_dapm_cfg->sensor_group_cfg[group_id].sensor_cfg[idx_dapm].type;
    }

    /* 2.) Get the real configured number of sensors and sensor array elements */
    ret_value = GetConfiguredSensors(p_sensor_cfg);

    return ret_value;
}

#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
/**
 * fills the sensor-configuration array with data from the DAPM-config and returns the number of configured sensors
 *
 * \param[out] p_sensor_cfg a pointer to a buffer to be filled with the DAPM internal sensor configuration.
 * \param[in] p_dapm_cfg a pointer to a buffer to holding the external DAPM sensor configuration.
 * \param[in] group_id specifies the group id \li 0 - front sensor group, \li 1 - rear sensor group.
 * \return number of configured sensors of the given group
 * requirement    SwHLDesign_DAS_8449
 */
u8 DAPM_SvcGetSensorDoorCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id)
{
    u8 ret_value = 0;
    u8 idx_dapm;
    u8 temp_idx;
    u8 new_idx;

    XDAPM_ASSERT(p_sensor_cfg != NULL);
    XDAPM_ASSERT(p_dapm_cfg != NULL);

    /* for the sensors on the side of the car the complete left side is configured and will be mirrored for
     * the right side
     * following sensors are configured:
     * LRE / LRM / LRC / LFC / LFM / LFE
     * The sub-Modules need the Sensor-Configuration in the order:
     * LRE [0] / LRM [1] / LRC [2] / LFC [3] / LFM [4] / LFE [5] (this is the example for 6 sensors)
     * RRE [5] / RRM [4] / RRC [3] / RFC [2] / RFM [1] / RFE [0] (this is the example for 6 sensors) */

    /* 1.) Fill the sensor-config array with the configuration data, only */
    /*     equal max sensor numbers are supported */
    XDAPM_ASSERT(((DAPM_MAX_DOOR_SENSORS_PER_SIDE % 2) == 0));

    for (temp_idx = 0; temp_idx < DAPM_MAX_DOOR_SENSORS_PER_SIDE; temp_idx++)
    {
        if( group_id == DAPM_SENSOR_GROUP_CFG_LEFT_ID)
        {
            p_sensor_cfg[temp_idx].pose.p.y = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[temp_idx].pose_p_y_mm;
            p_sensor_cfg[temp_idx].pose.ang_u16f = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[temp_idx].ang_u16f;
            p_sensor_cfg[temp_idx].spatial_alloc = CAPP_SPA_LEFT;

            p_sensor_cfg[temp_idx].height_cm = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[temp_idx].height_cm;
            p_sensor_cfg[temp_idx].pose.p.x = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[temp_idx].pose_p_x_mm;
            p_sensor_cfg[temp_idx].type = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[temp_idx].type;

        }
        else if( group_id == DAPM_SENSOR_GROUP_CFG_RIGHT_ID)
        {
            new_idx = ((DAPM_MAX_DOOR_SENSORS_PER_SIDE - 1) - temp_idx);
            int_fast8_t tmp_src_idx = temp_idx-(p_dapm_cfg->us_num_sensors.num_sensors_door%2);

            if(tmp_src_idx < 0)
            {
                (void)memset(&p_sensor_cfg[new_idx],0,sizeof(p_sensor_cfg[new_idx]));
            }
            else
            {
                p_sensor_cfg[new_idx].pose.p.y = (si16)((-1)*p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[tmp_src_idx].pose_p_y_mm);
                p_sensor_cfg[new_idx].pose.ang_u16f = MTLI_NegateAngU16(p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[tmp_src_idx].ang_u16f);
            p_sensor_cfg[new_idx].spatial_alloc = CAPP_SPA_RIGHT;

                p_sensor_cfg[new_idx].height_cm = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[tmp_src_idx].height_cm;
                p_sensor_cfg[new_idx].pose.p.x = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[tmp_src_idx].pose_p_x_mm;
                p_sensor_cfg[new_idx].type = p_dapm_cfg->sensor_door_cfg.sensor_left_cfg[tmp_src_idx].type;
            }
        }
        else
        {
            // error
        }
    }
    ret_value = GetConfiguredDoorSensors(p_sensor_cfg);

    return ret_value;
}
#  endif


#  if (F_DAS_DDP_1 == F_DAS_ON)
/**
 * fills the sensor-configuration array with data from the DAPM-config and returns the number of configured sensors
 *
 * \param[out] p_sensor_cfg a pointer to a buffer to be filled with the DAPM internal sensor configuration.
 * \param[in] p_dapm_cfg a pointer to a buffer to holding the external DAPM sensor configuration.
 * \param[in] group_id specifies the group id \li 0 - front sensor group, \li 1 - rear sensor group.
 * \return number of configured sensors of the given group
 * requirement    SwHLDesign_DAS_8449
 */
u8 DAPM_SvcGetSensorDdpCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id)
{
    u8 ret_value = 0;
    u8 idx_dapm;
    u8 temp_idx;
    si8 new_idx;

    /* 1.) Fill the sensor-config array with the configuration data, only */
    /*     equal max sensor numbers are supported */
    XDAPM_ASSERT(((DAPM_MAX_SUPP_SENSORS_PER_SIDE % 2) == 0));

    for (temp_idx = 0; temp_idx < DAPM_MAX_SUPP_SENSORS_PER_SIDE; temp_idx++)
    {
        if( group_id == DAPM_SENSOR_GROUP_CFG_FRONT_ID)
        {
            p_sensor_cfg[temp_idx].pose.p.y = p_dapm_cfg->sensor_ddp_cfg[temp_idx].pose_p_y_mm;
            p_sensor_cfg[temp_idx].pose.ang_u16f = p_dapm_cfg->sensor_ddp_cfg[temp_idx].ang_u16f;
            p_sensor_cfg[temp_idx].spatial_alloc = CAPP_SPA_LEFT;
            p_sensor_cfg[temp_idx].mount_type = (enum ULFC_sens_mount_type_E)p_dapm_cfg->sensor_ddp_cfg[temp_idx].mount_type;

            p_sensor_cfg[temp_idx].height_cm = p_dapm_cfg->sensor_ddp_cfg[temp_idx].height_cm;
            p_sensor_cfg[temp_idx].pose.p.x = p_dapm_cfg->sensor_ddp_cfg[temp_idx].pose_p_x_mm;
            p_sensor_cfg[temp_idx].type = p_dapm_cfg->sensor_ddp_cfg[temp_idx].type;
        }
        else
        {
            new_idx = (temp_idx - (DAPM_MAX_SUPP_SENSORS_PER_SIDE - 1));
            new_idx = (si8)MTLI_AbsSatSi16(new_idx);

            p_sensor_cfg[new_idx].pose.p.y = (si16)-p_dapm_cfg->sensor_ddp_cfg[temp_idx].pose_p_y_mm;
            p_sensor_cfg[new_idx].pose.ang_u16f = MTLI_NegateAngU16(p_dapm_cfg->sensor_ddp_cfg[temp_idx].ang_u16f);
            p_sensor_cfg[new_idx].spatial_alloc = CAPP_SPA_RIGHT;

            switch ((enum ULFC_sens_mount_type_E)(p_dapm_cfg->sensor_ddp_cfg[temp_idx].mount_type))
            {
            case ULFC_VMP_FIXED_PART:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_FIXED_PART;
                break;
            case ULFC_VMP_DOOR_FRONT_LEFT:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_DOOR_FRONT_RIGHT;
                break;
            case ULFC_VMP_DOOR_REAR_LEFT:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_DOOR_REAR_RIGHT;
                break;
            case ULFC_VMP_DECK_LID:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_DECK_LID;
                break;
            case ULFC_VMP_DOOR_HANDLE:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_DOOR_HANDLE;
                break;
            default:
                p_sensor_cfg[new_idx].mount_type = ULFC_VMP_FIXED_PART;
                break;
            }

            p_sensor_cfg[new_idx].height_cm = p_dapm_cfg->sensor_ddp_cfg[temp_idx].height_cm;
            p_sensor_cfg[new_idx].pose.p.x = p_dapm_cfg->sensor_ddp_cfg[temp_idx].pose_p_x_mm;
            p_sensor_cfg[new_idx].type = p_dapm_cfg->sensor_ddp_cfg[temp_idx].type;
        }
    }

    /* 2.) Get the real configured number of sensors and sensor array elements */
    ret_value = GetConfiguredSensors(p_sensor_cfg);

    return ret_value;
}
#  endif
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */

/**
 * fills the vehicle geometry struct with the data of the CONF mirror
 * \param[out] p_vehicle_cfg pointer to the vehicle geometry data buffer where the geometry shall be put to.
 * \param[in] p_dapm_cfg pointer to a buffer containing the input vehicle geometry data.
 *
 */
void DAPM_SvcFillVehicleGeometry(struct CAPP_vehicle_geometry_S *p_vehicle_cfg,
    const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    u16 mirror_outer_pt_mm_y;

    XDAPM_ASSERT(p_vehicle_cfg != NULL);
    XDAPM_ASSERT(p_dapm_cfg != NULL);

    (void) memset(p_vehicle_cfg, 0, sizeof(*p_vehicle_cfg));

    /* Fill vehicle geometry structure */
    /** \todo TS-07.12.15 correct direct casts to si16 (undefined behavior) */
    p_vehicle_cfg->length_mm = (si16)p_dapm_cfg->vehicle_cfg.length_mm;
    p_vehicle_cfg->width_mm = (si16)p_dapm_cfg->vehicle_cfg.width_mm;
    p_vehicle_cfg->wheel_base_mm = (si16)p_dapm_cfg->vehicle_cfg.wheel_base_mm;
    p_vehicle_cfg->front_axle_to_front_mm = (si16)p_dapm_cfg->vehicle_cfg.front_axle_to_front_mm;
    p_vehicle_cfg->rear_axle_to_rear_mm =
        (si16)(p_dapm_cfg->vehicle_cfg.length_mm
            - p_dapm_cfg->vehicle_cfg.front_axle_to_front_mm
            - p_dapm_cfg->vehicle_cfg.wheel_base_mm);
    p_vehicle_cfg->max_wheel_angle_u16f = p_dapm_cfg->vehicle_cfg.max_wheel_angle_front_u16f;
    p_vehicle_cfg->track_width_rear_mm = (si16)p_dapm_cfg->vehicle_cfg.track_width_rear_mm;
    p_vehicle_cfg->outline_front_mm.x = (si16)p_dapm_cfg->vehicle_cfg.outline_dist_front_x_mm;
    p_vehicle_cfg->outline_front_mm.y = (si16)p_dapm_cfg->vehicle_cfg.outline_dist_front_y_mm;
    p_vehicle_cfg->outline_rear_mm.x = (si16)p_dapm_cfg->vehicle_cfg.outline_dist_rear_x_mm;
    p_vehicle_cfg->outline_rear_mm.y = (si16)p_dapm_cfg->vehicle_cfg.outline_dist_rear_y_mm;
    p_vehicle_cfg->max_rear_wheel_angle_u16f = (si16)p_dapm_cfg->vehicle_cfg.max_wheel_angle_rear_u16f;
    p_vehicle_cfg->default_wheel_circ_front_mm = (si16)p_dapm_cfg->vehicle_cfg.default_wheel_circ_front_mm;
    p_vehicle_cfg->default_wheel_circ_rear_mm = (si16)p_dapm_cfg->vehicle_cfg.default_wheel_circ_rear_mm;
    p_vehicle_cfg->trailer_hitch_length_mm = (u16)p_dapm_cfg->bumper_hitch_distance_cm * 10;
    p_vehicle_cfg->tire_width_mm = p_dapm_cfg->vehicle_cfg.tire_width_mm;
    mirror_outer_pt_mm_y = (p_dapm_cfg->vehicle_cfg.width_mm / 2) + p_dapm_cfg->vehicle_cfg.mirror_size_y_mm;
    XDAPM_ASSERT(
        (bool_T)((mirror_outer_pt_mm_y <= SI16_MAX) && (p_dapm_cfg->vehicle_cfg.mirror_base_pt_x_mm <= SI16_MAX)));
    p_vehicle_cfg->mirror_outer_pt_mm.x = (si16)MTLI_MinU16(p_dapm_cfg->vehicle_cfg.mirror_base_pt_x_mm, SI16_MAX);
    p_vehicle_cfg->mirror_outer_pt_mm.y = (si16)MTLI_MinU16(mirror_outer_pt_mm_y, SI16_MAX);
    p_vehicle_cfg->mirror_x_size_mm = p_dapm_cfg->vehicle_cfg.mirror_size_x_mm;
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    p_vehicle_cfg->trailer_hitch_halfwidth_area_mm = OBJC_STA_MAX_DIST_BETWEEN_PTS / 2;
#endif
    p_vehicle_cfg->vehicle_contour_angle_rear_u16f = p_dapm_cfg->vehicle_cfg.vehicle_contour_angle_rear_u16f;

    p_vehicle_cfg->driver_side = (enum CAPP_side_E)p_dapm_cfg->vehicle_cfg.driver_side;
    p_vehicle_cfg->front_side_corner_dist_x_mm = p_dapm_cfg->vehicle_cfg.front_side_corner_dist_x_mm;
    p_vehicle_cfg->front_bumper_corner_dist_y_mm = p_dapm_cfg->vehicle_cfg.front_bumper_corner_dist_y_mm;
    p_vehicle_cfg->rear_side_corner_dist_x_mm = p_dapm_cfg->vehicle_cfg.rear_side_corner_dist_x_mm;
    p_vehicle_cfg->rear_bumper_corner_dist_y_mm = p_dapm_cfg->vehicle_cfg.rear_bumper_corner_dist_y_mm;
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_vehicle_cfg->height_cabin_mm = p_dapm_cfg->vehicle_cfg.height_cabin_mm;
    p_vehicle_cfg->height_bonnet_mm = p_dapm_cfg->vehicle_cfg.height_bonnet_mm;
    p_vehicle_cfg->height_trunk_mm = p_dapm_cfg->vehicle_cfg.height_trunk_mm;
    p_vehicle_cfg->rear_axle_to_cabin_front_mm = p_dapm_cfg->vehicle_cfg.rear_axle_to_cabin_front_mm;
    p_vehicle_cfg->rear_axle_to_cabin_rear_mm = p_dapm_cfg->vehicle_cfg.rear_axle_to_cabin_rear_mm;
    p_vehicle_cfg->rear_axle_to_bonnet_mm = p_dapm_cfg->vehicle_cfg.rear_axle_to_bonnet_mm;
    p_vehicle_cfg->rear_axle_to_trunk_mm = p_dapm_cfg->vehicle_cfg.rear_axle_to_trunk_mm;
#endif
    p_vehicle_cfg->dist_pillar_b_to_rear_axle_mm = p_dapm_cfg->vehicle_cfg.dist_pillar_b_to_rear_axle_cm * 10u;
    p_vehicle_cfg->rear_out_part_mid_point_y_mm = (si16)p_dapm_cfg->vehicle_cfg.rear_out_part_mid_point_y_mm;
    p_vehicle_cfg->rear_out_part_size_x_mm = p_dapm_cfg->vehicle_cfg.rear_out_part_size_x_mm;
    p_vehicle_cfg->rear_out_part_size_y_mm = p_dapm_cfg->vehicle_cfg.rear_out_part_size_y_mm;
}

#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
/**
 * abstracts the park mode information if a park mode is set by the application which is associated
 * to the exploration mode feature.
 * \param[in] DAPM_active_operator_E specifies the park mode as set by the application
 * \return \li \c TRUE if the park mode associates to the exploration mode feature, \li \c FALSE otherwise.
 */
bool_T DAPM_SvcIsExplorationModeSet(enum DAPM_active_operator_E active_operator)
{
    return (bool_T) (active_operator == DAPM_AO_EXPLORATION_MODE);
}
#endif

/**
 * switches the mini-DAPM state according to the provided update_info data. The function has to be called before
 * the cyclic actions of the particular mini-DAPM are executed.
 * \param[inout] curr_dapm_state a pointer to a buffer to read / write the current mini DAPMs state from / to.
 * \param[in] update_info a pointer to a buffer to read the input conditions for the transitions from.
 */
void DAPM_SvcSwitchStatePre(struct DAPM_state_data_S *curr_dapm_state, const struct DAPM_svc_update_S *update_info)
{
    /* switch state according to main DAPM */
    XDAPM_ASSERT(curr_dapm_state != NULL);
    XDAPM_ASSERT(update_info != NULL);

    switch (curr_dapm_state->state)
    {
    case DAPM_STATE_STANDBY:
        if (update_info->goto_updating != FALSE)
        {
            curr_dapm_state->state = DAPM_STATE_UPDATING;
        }
        break;
    case DAPM_STATE_UPDATING:
        if (update_info->goto_standby != FALSE)
        {
            curr_dapm_state->state = DAPM_STATE_STANDBY;
        }
        break;
    case DAPM_STATE_OFF:
    case DAPM_STATE_SHUTDOWN:
    case DAPM_STATE_ERROR:
        /* stay in state off / error / shutdown */
        break;
    default:
        /* state not implemented */
        XDAPM_ASSERT(FALSE);
        break;
    }

    /* do this transition check always with highest priority */
    if (update_info->goto_shutdown != FALSE)
    {
        curr_dapm_state->state = DAPM_STATE_SHUTDOWN;
    }
}

/**
 * switches the mini-DAPM state according to the provided GSS update state data. The function has to be called after
 * the cyclic actions of the particular mini-DAPM are executed. It also fills the mini-DAPMs error code according
 * to the provided error code from the GSS-update.
 * \param[inout] curr_dapm_state a pointer to a buffer to read / write the current mini DAPMs state from / to.
 * \param[in] gss_state the current GSS state after an update call.
 * \param[in] gss_error_code the current GSS error code after an update call.
 * \param[in] fusa_flag the current fusa flag of the submodule.
 */
void DAPM_SvcSwitchStatePost(struct DAPM_state_data_S *curr_dapm_state, enum CAPP_state_E gss_state,
                             enum CAPP_error_code_E gss_error_code, bool_T fusa_flag)
{
    XDAPM_ASSERT(curr_dapm_state != NULL);
    /* SM_DAPM_State_Valid Mechanism 1, for submodules */
    if ((gss_state != CAPP_STATE_ERROR) && (gss_state != CAPP_STATE_STANDBY) && (gss_state != CAPP_STATE_UPDATING))
    {
        XDAPM_ASSERT(FALSE);
        curr_dapm_state->safety_flag = TRUE;
        curr_dapm_state->state = DAPM_STATE_ERROR;
    }
    /* SM_DAPM_State_Valid Mechanism 2, for submodules */
    if ((gss_state != CAPP_STATE_ERROR) && (gss_error_code != CAPP_ERR_NONE))
    {
        XDAPM_ASSERT(FALSE);
        curr_dapm_state->safety_flag = TRUE;
        curr_dapm_state->state = DAPM_STATE_ERROR;
    }

    /* SM_DAPM_Is_Safety_Fault_Detected_Valid (SM_63) */
    if ((fusa_flag != FALSE) && (fusa_flag != TRUE))
    {
        XDAPM_ASSERT(FALSE);
        curr_dapm_state->safety_flag = TRUE;
    }

    /* switch state according to main DAPM */
    switch (curr_dapm_state->state)
    {
    case DAPM_STATE_UPDATING:
        /*fusa flag updated only if the submodule is updating*/
        if (fusa_flag != FALSE)
        {
            curr_dapm_state->safety_flag = TRUE;
        }
        switch (gss_state)
        {
        case CAPP_STATE_ERROR:
            curr_dapm_state->state = DAPM_STATE_ERROR;
            break;
        case CAPP_STATE_STANDBY:
        case CAPP_STATE_UPDATING:
            curr_dapm_state->state = DAPM_STATE_UPDATING;
            break;
        /* This case is not reachable */
        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
        default:
        DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
            /* invalid state to map */
            XDAPM_ASSERT(FALSE);
            break;
        }
        curr_dapm_state->error_code = gss_error_code;
        break;
    case DAPM_STATE_STANDBY:
    case DAPM_STATE_OFF:
    case DAPM_STATE_ERROR:
    case DAPM_STATE_SHUTDOWN:
        /* stay in state off / error / standby / shutdown */
        break;
    default:
        /* state not implemented */
        XDAPM_ASSERT(FALSE);
        break;
    }
}


#if ((F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
/**
 * converts the DAPM sensor configuration into ULFX sensor group configuration.
 * \param[in] p_dapm_cfg a pointer to a buffer containing the DAPM sensor configuration.
 * \param[out] p_sensor_grps a pointer to a buffer to be filled with the ULFX sensor group configruation.
 */
void DAPM_SvcFillUlfcSensorGrps(struct ULFC_sensors_S *p_sensor_grps, const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    struct sensor_group_it_S
    {
        struct ULFC_sensor_S *sensor_grp;
        enum DAPM_sensor_group_cfg_id_E grp_id;
        u8 *num_sens_grp;
    };
    u8 temp_u8;
    u8 i;
    struct sensor_group_it_S sensor_group_it[] =
    {
        {NULL, DAPM_SENSOR_GROUP_CFG_REAR_ID, 0},
        {NULL, DAPM_SENSOR_GROUP_CFG_FRONT_ID, 0}
    };

    XDAPM_ASSERT(p_sensor_grps != NULL);
    XDAPM_ASSERT(p_dapm_cfg != NULL);

#if (ULFC_MAX_SENS_GRP1 > 0)
    sensor_group_it[0].sensor_grp = p_sensor_grps->cfg_us_sens_grp1;
    sensor_group_it[0].num_sens_grp = &p_sensor_grps->num_sens_grp1;
#endif
#if (ULFC_MAX_SENS_GRP0 > 0)
    sensor_group_it[1].sensor_grp = p_sensor_grps->cfg_us_sens_grp0;
    sensor_group_it[1].num_sens_grp = &p_sensor_grps->num_sens_grp0;
#endif

    for (i = 0; i < (sizeof(sensor_group_it) / sizeof(sensor_group_it[0])); i++)
    {
        struct DAPM_svc_us_sensor_S temp_sensor_cfg[DAPM_MAX_SUPP_SENSORS_PER_SIDE];
        /* SENSOR CONFIG */
#if (F_DAS_DDP_1 == F_DAS_ON)
        *(sensor_group_it[i].num_sens_grp) =
            DAPM_SvcGetSensorDdpCfg(&temp_sensor_cfg[0], p_dapm_cfg, sensor_group_it[i].grp_id);
#else
        *(sensor_group_it[i].num_sens_grp) =
            DAPM_SvcGetSensorCfg(&temp_sensor_cfg[0], p_dapm_cfg, sensor_group_it[i].grp_id);
#endif

        for (temp_u8 = 0; temp_u8 < *(sensor_group_it[i].num_sens_grp); temp_u8++)
        {
            sensor_group_it[i].sensor_grp[temp_u8].mounting.pose = temp_sensor_cfg[temp_u8].pose;
            sensor_group_it[i].sensor_grp[temp_u8].mounting.height_mm = temp_sensor_cfg[temp_u8].height_cm * 10;
#if (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)
#  if (F_DAS_DDP_1 == F_DAS_ON)
            sensor_group_it[i].sensor_grp[temp_u8].mounting.type =
                (enum ULFC_sens_mount_type_E)temp_sensor_cfg[temp_u8].mount_type;
#  else
            sensor_group_it[i].sensor_grp[temp_u8].mounting.type = ULFC_VMP_FIXED_PART;
#  endif
#endif
            sensor_group_it[i].sensor_grp[temp_u8].type = (enum ULFC_sens_type_E)temp_sensor_cfg[temp_u8].type;
            sensor_group_it[i].sensor_grp[temp_u8].spatial_alloc =
                (enum CAPP_spatial_alloc_E)temp_sensor_cfg[temp_u8].spatial_alloc;
        }
    }
}
#endif


#if ((F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
/**
 * converts the DAPM sensor configuration into ULFX sensor group configuration.
 * \param[in] p_dapm_cfg a pointer to a buffer containing the DAPM sensor configuration.
 * \param[out] p_sensor_grps a pointer to a buffer to be filled with the ULFX sensor group configruation.
 */
void DAPM_SvcFillUsfmSensorGrps(struct USFM_sensors_cfg_S *p_sensor_grps, const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    struct sensor_group_it_S
    {
        struct ULFC_sensor_S *sensor_grp;
        enum DAPM_sensor_group_cfg_id_E grp_id;
        u8 *num_sens_grp;
    };
    u8 temp_u8;
    u8 i;
    u8 max_group_num = 0;
    struct sensor_group_it_S sensor_group_it[] =
    {
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
        {NULL, DAPM_SENSOR_GROUP_CFG_REAR_ID, 0},
        {NULL, DAPM_SENSOR_GROUP_CFG_FRONT_ID, 0},
        {NULL, DAPM_SENSOR_GROUP_CFG_LEFT_ID, 0},
        {NULL, DAPM_SENSOR_GROUP_CFG_RIGHT_ID, 0}
#  else
        {NULL, DAPM_SENSOR_GROUP_CFG_REAR_ID, 0},
        {NULL, DAPM_SENSOR_GROUP_CFG_FRONT_ID, 0}
#  endif
    };

    XDAPM_ASSERT(p_sensor_grps != NULL);
    XDAPM_ASSERT(p_dapm_cfg != NULL);

#if (ULFC_MAX_SENS_GRP1 > 0)
    sensor_group_it[0].sensor_grp = p_sensor_grps->sensor_cfg_grp_array[1].cfg_us_sens;
    sensor_group_it[0].num_sens_grp = &p_sensor_grps->sensor_cfg_grp_array[1].num_sensors;
    max_group_num++;
#endif
#if (ULFC_MAX_SENS_GRP0 > 0)
    sensor_group_it[1].sensor_grp = p_sensor_grps->sensor_cfg_grp_array[0].cfg_us_sens;
    sensor_group_it[1].num_sens_grp = &p_sensor_grps->sensor_cfg_grp_array[0].num_sensors;
    max_group_num++;
#endif
#if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
#  if (USFC_MAX_SENS_GRP2 > 0)
    sensor_group_it[2].sensor_grp = p_sensor_grps->sensor_cfg_grp_array[2].cfg_us_sens;
    sensor_group_it[2].num_sens_grp = &p_sensor_grps->sensor_cfg_grp_array[2].num_sensors;
    max_group_num++;
#  endif
#  if (USFC_MAX_SENS_GRP3 > 0)
    sensor_group_it[3].sensor_grp = p_sensor_grps->sensor_cfg_grp_array[3].cfg_us_sens;
    sensor_group_it[3].num_sens_grp = &p_sensor_grps->sensor_cfg_grp_array[3].num_sensors;
    max_group_num++;
#  endif
#endif

    for (i = 0; i < max_group_num; i++)
    {
        struct DAPM_svc_us_sensor_S temp_sensor_cfg[DAPM_MAX_SUPP_SENSORS_PER_SIDE];

        (void) memset(&(temp_sensor_cfg), 0, sizeof(temp_sensor_cfg));

        /* SENSOR CONFIG */
#if (F_DAS_DDP_1 == F_DAS_ON)
        *(sensor_group_it[i].num_sens_grp) =
            DAPM_SvcGetSensorDdpCfg(&temp_sensor_cfg[0], p_dapm_cfg, sensor_group_it[i].grp_id);
#else
    if ( i < 2 )
    {
        *(sensor_group_it[i].num_sens_grp) =
                        DAPM_SvcGetSensorCfg(&temp_sensor_cfg[0], p_dapm_cfg, sensor_group_it[i].grp_id);
    }
    else
    {
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
         *(sensor_group_it[i].num_sens_grp) =
                DAPM_SvcGetSensorDoorCfg(&temp_sensor_cfg[0], p_dapm_cfg, sensor_group_it[i].grp_id);
#  else
            /* do nothing */
#  endif
    }
#endif

        for (temp_u8 = 0; temp_u8 < *(sensor_group_it[i].num_sens_grp); temp_u8++)
        {
            sensor_group_it[i].sensor_grp[temp_u8].mounting.pose = temp_sensor_cfg[temp_u8].pose;
            sensor_group_it[i].sensor_grp[temp_u8].mounting.height_mm = temp_sensor_cfg[temp_u8].height_cm * 10;
#  if (F_DAS_DDP_1 == F_DAS_ON)
            sensor_group_it[i].sensor_grp[temp_u8].mounting.type =
                (enum ULFC_sens_mount_type_E)temp_sensor_cfg[temp_u8].mount_type;
#  else
            sensor_group_it[i].sensor_grp[temp_u8].mounting.type = ULFC_VMP_FIXED_PART;
#  endif
            sensor_group_it[i].sensor_grp[temp_u8].type = (enum ULFC_sens_type_E)temp_sensor_cfg[temp_u8].type;
            sensor_group_it[i].sensor_grp[temp_u8].spatial_alloc =
                (enum CAPP_spatial_alloc_E)temp_sensor_cfg[temp_u8].spatial_alloc;
        }
    }
}
#endif


#if ((F_DAS_ULSD_AK_1 == F_DAS_ON) || (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_FUN_1 == F_DAS_ON)) && (F_DAS_ULS_1 == F_DAS_ON)
/**
 * tells if the number of configured sensors is accepted by the system.
 *
 * \param[in] num_sens_rear the number of configured sensors for the rear side.
 * \param[in] num_sens_front the number of configured sensors for the front side.
 * \param[in] p_dapm_cfg a pointer to a buffer holding the external DAPM sensor configuration.
 *
 * \return \li \c TRUE if the config was OK, \li \c FALSE otherwise.
 */
bool_T DAPM_SvcIsNumSensorsAccepted(u8 num_sens_rear, u8 num_sens_front, const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    bool_T ret_val = TRUE;
    XDAPM_ASSERT(p_dapm_cfg != NULL);
    /* Check number of sensors */
    if ((num_sens_front > DAPM_NUM_SENSORS_FRONT) ||
        (num_sens_front != p_dapm_cfg->us_num_sensors.num_sensors_front) ||
        (num_sens_rear > DAPM_NUM_SENSORS_REAR) ||
        (num_sens_rear != p_dapm_cfg->us_num_sensors.num_sensors_rear))
    {
        ret_val = FALSE;
    }

    return ret_val;
}

/**
 * tells if the position of the configured sensors is accepted by the system.
 *
 * @param p_sensor_cfg
 *
 * \return \li \c TRUE if the config was OK, \li \c FALSE otherwise.
 */
bool_T DAPM_SvcIsSensorPoseAccepted(const struct DAPM_svc_us_sensor_S *p_sensor_cfg)
{
    u8 temp_idx = 0;
    bool_T ret_val = TRUE;

    /* DAPM_ULS_I38 */
    for (temp_idx = 0; temp_idx < DAPM_MAX_SUPP_SENSORS_PER_SIDE; temp_idx++)
    {
        /* Can not be True as x is SI16 and checks for being inside valid range [SI16_MIN, SI16MAX] */
        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
        if ( (p_sensor_cfg[temp_idx].pose.p.x < LOC_SEN_MIN_POS_X) || (p_sensor_cfg[temp_idx].pose.p.x > LOC_SEN_MAX_POS_X) )
        DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
        {
            ret_val = FALSE;
        }

        /* Can not be True as y is SI16 and checks for being inside valid range [SI16_MIN, SI16MAX] */
        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
        if ( (p_sensor_cfg[temp_idx].pose.p.y < LOC_SEN_MIN_POS_Y) || (p_sensor_cfg[temp_idx].pose.p.y > LOC_SEN_MAX_POS_Y) )
        DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
        {
            ret_val = FALSE;
        }

        /* Can not be True as ang_u16f is U16 and checks for being inside valid range [U16_MIN, U16MAX] */
        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
        if ( (p_sensor_cfg[temp_idx].pose.ang_u16f < LOC_SEN_MIN_ANG) || (p_sensor_cfg[temp_idx].pose.ang_u16f > LOC_SEN_MAX_ANG) )
        DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
        {
            ret_val = FALSE;
        }
    }

    return ret_val;
}

#endif

#if ((F_DAS_ULS_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
/**
 * tells if the number of configured sensors is accepted by the system.
 *
 * \param[in] num_sens_right the number of configured sensors for the right side.
 * \param[in] num_sens_left the number of configured sensors for the left side.
 * \param[in] p_dapm_cfg a pointer to a buffer holding the external DAPM sensor configuration.
 *
 * \return \li \c TRUE if the config was OK, \li \c FALSE otherwise.
 */
bool_T DAPM_SvcIsNumDoorSensorsAccepted(u8 num_sens_right, u8 num_sens_left, const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    bool_T ret_val = TRUE;
    XDAPM_ASSERT(p_dapm_cfg != NULL);
    /* Check number of sensors */
    if ((num_sens_left  >  DAPM_NUM_SENSORS_LEFT) ||
        (num_sens_left  != p_dapm_cfg->us_num_sensors.num_sensors_door) ||
        (num_sens_right >  DAPM_NUM_SENSORS_RIGHT) ||
        (num_sens_right != p_dapm_cfg->us_num_sensors.num_sensors_door))
    {
        ret_val = FALSE;
    }

    return ret_val;
}
#endif

bool_T DAPM_SvcIsReverseGearIn(enum CAPP_gear_lever_position_E gear_lever_pos)
{
    bool_T is_reverse_gear_in;

    if (gear_lever_pos == CAPP_GLP_POSITION_R)
    {
        is_reverse_gear_in = TRUE;
    }
    else
    {
        is_reverse_gear_in = FALSE;
    }
    return is_reverse_gear_in;
}

#if (F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
/**
 * configures the common part of mini DAPM dapm_odo.
 * \param[in] veh_common_cfg a pointer to a buffer containing the configuration for the
 *            veh_common_cfg of COLA subsystem.
 * \param[in] cast_common_cfg a pointer to a buffer containing the configuration for the
 *            cast_common_cfg of COLA subsystem.
 * \param[in] odot_cfg a pointer to a buffer containing the configuration for the COLA subsystem.
 * \param[in] dapm_cfg a pointer to a buffer containing the common DAPM configuration.
 */
void DAPM_SvcFillCommonOdomCfg(struct ODOC_vehicle_common_config_S *veh_common_cfg,
        struct ODOC_cast_common_cfg_S *cast_common_cfg, const struct DAPM_odom_cfg_S *odot_cfg,
        const struct DAPM_dapm_cfg_S *dapm_cfg)
{
    struct ODOC_cfg_str_steer_table_S str_table;
    u8 temp_idx;

    XDAPM_ASSERT(veh_common_cfg != NULL);
    XDAPM_ASSERT(odot_cfg != NULL);
    XDAPM_ASSERT(dapm_cfg != NULL);
    XDAPM_ASSERT(cast_common_cfg != NULL);

    for (temp_idx = 0; temp_idx < DAPM_TABLE_SIZE_STRS; temp_idx++)
    {
        str_table.swa[temp_idx] = dapm_cfg->steer_in_out_front_tbl[temp_idx];
        str_table.steer_to_fwa_fwd[temp_idx] = (si16) dapm_cfg->wheel_ang_front_fw_tbl_u16f[temp_idx];
        str_table.steer_to_fwa_bwd[temp_idx] = (si16) dapm_cfg->wheel_ang_front_bw_tbl_u16f[temp_idx];
    }
    str_table.num_entries = DAPM_TABLE_SIZE_STRS;

    ODOC_StrConvSteerTable((&veh_common_cfg->steer_fwa_conv), &str_table);
    veh_common_cfg->timestamp_correction_offset_2us = dapm_cfg->odom_timestamp_correction_offset_2us;
    cast_common_cfg->fast_standstill_time_ms = odot_cfg->cast_cfg.fast_standstill_time_ms;
    cast_common_cfg->slow_standstill_time_ms = odot_cfg->cast_cfg.slow_standstill_time_ms;
}
#endif

/**
 * configures the mini DAPM dapm_odo.
 * \param[in] odom_cfg_res a pointer to a buffer containing the configuration for the COLA subsystem.
 * \param[in] odot_cfg a pointer to a buffer containing the configuration for the COLA subsystem.
 * \param[in] dapm_cfg a pointer to a buffer containing the common DAPM configuration.
 */
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void DAPM_SvcFillInternalOdomCfg(struct ODOM_cfg_S *odom_cfg_res, const struct DAPM_odom_cfg_S *odot_cfg,
        const struct DAPM_dapm_cfg_S *dapm_cfg)
{
    XDAPM_ASSERT(odom_cfg_res != NULL);
    XDAPM_ASSERT(odot_cfg != NULL);
    XDAPM_ASSERT(dapm_cfg != NULL);

    odom_cfg_res->veh_cfg.pulses_per_rotation = odot_cfg->int_veh_cfg.odom_pulses_per_rotation_rear;
    odom_cfg_res->veh_cfg.max_veh_ang_correction_si16f = odot_cfg->int_veh_cfg.max_veh_ang_correction_si16f;
    odom_cfg_res->veh_cfg.wheel_angle_delay_ms = odot_cfg->int_veh_cfg.wheel_angle_delay_ms;
    odom_cfg_res->veh_cfg.min_wheel_circum_mm = odot_cfg->int_veh_cfg.min_wheel_circum_mm;
    odom_cfg_res->veh_cfg.max_wheel_circum_mm = odot_cfg->int_veh_cfg.max_wheel_circum_mm;
    odom_cfg_res->veh_cfg.track_width_offset_rear_mm = odot_cfg->int_veh_cfg.track_width_offset_rear_mm;
    odom_cfg_res->veh_cfg.max_wheel_pulse_cnt = (u16)odot_cfg->int_veh_cfg.odom_max_wheel_pulse_rear;
    odom_cfg_res->veh_cfg.motion_model = (enum ODOC_motion_model_E)odot_cfg->int_veh_cfg.motion_model;
    odom_cfg_res->veh_cfg.track_width_mm = dapm_cfg->vehicle_cfg.track_width_rear_mm;
    odom_cfg_res->veh_cfg.wheel_base_mm = dapm_cfg->vehicle_cfg.wheel_base_mm;
    odom_cfg_res->veh_cfg.wheel_circum_mm = (f32) dapm_cfg->vehicle_cfg.default_wheel_circ_rear_mm;
    odom_cfg_res->veh_cfg.adj_cfg.max_angle_allowed = odot_cfg->adj_cfg.max_angle_allowed;
    odom_cfg_res->veh_cfg.adj_cfg.adj_min_angle_allowed = odot_cfg->adj_cfg.adj_min_angle_allowed;
    odom_cfg_res->veh_cfg.adj_cfg.adj_min_velocity_time_ms = odot_cfg->adj_cfg.adj_min_velocity_time_ms;
    odom_cfg_res->veh_cfg.adj_cfg.adj_task_cnt_sample_time_ms = odot_cfg->adj_cfg.adj_task_cnt_sample_time_ms;
    odom_cfg_res->veh_cfg.adj_cfg.adj_max_task_cnt_time_ms = odot_cfg->adj_cfg.adj_max_task_cnt_time_ms;
    odom_cfg_res->veh_cfg.adj_cfg.adj_min_pulses = odot_cfg->adj_cfg.adj_min_pulses;
    odom_cfg_res->cast_cfg.nb_pulses_release_fast_standstill = odot_cfg->cast_cfg.nb_pulses_release_fast_standstill;
    odom_cfg_res->cast_cfg.nb_pulses_release_slow_standstill = odot_cfg->cast_cfg.nb_pulses_release_slow_standstill;
    odom_cfg_res->drdi_cfg.wheel_cnt_for_sure = odot_cfg->drdi_cfg.wheel_cnt_for_sure;
    odom_cfg_res->veh_cfg.min_speed_to_use_yawrate_kph = odot_cfg->int_veh_cfg.min_speed_to_use_yawrate_kph;
    odom_cfg_res->veh_cfg.max_speed_to_use_mech_odom_kph = odot_cfg->int_veh_cfg.max_speed_to_use_mech_odom_kph;
    odom_cfg_res->cast_cfg.cycle_time_ms = odot_cfg->cast_cfg.cycle_time_ms;
}
#endif

/**
 * configures the mini DAPM dapm_odo.
 * \param[in] odom_ext_cfg_res a pointer to a buffer containing the configuration for the COLA subsystem.
 * \param[in] odot_cfg a pointer to a buffer containing the configuration for the COLA subsystem.
 */
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void DAPM_SvcFillExternalOdomCfg(struct ODOM_ext_cfg_S *odom_ext_cfg_res, const struct DAPM_odom_cfg_S *odot_cfg)
{
    odom_ext_cfg_res->ext_veh_pos_cfg.handle_overflow = (bool_T)odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.handle_overflow;
    odom_ext_cfg_res->ext_veh_pos_cfg.min_val_x_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.min_val_x_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.max_val_x_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.max_val_x_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.min_val_y_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.min_val_y_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.max_val_y_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.max_val_y_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.min_val_z_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.min_val_z_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.max_val_z_mm = odot_cfg->ext_veh_cfg.ext_veh_pos_cfg.max_val_z_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.dist_to_release_fast_stndstl_mm =
            odot_cfg->ext_veh_cfg.dist_to_release_fast_stndstl_mm;
    odom_ext_cfg_res->ext_veh_pos_cfg.dist_to_release_slow_stndstl_mm =
            odot_cfg->ext_veh_cfg.dist_to_release_slow_stndstl_mm;
    odom_ext_cfg_res->is_dr_dir_available = odot_cfg->ext_veh_cfg.is_dr_dir_available;
    odom_ext_cfg_res->is_standstill_available = (bool_T)odot_cfg->ext_veh_cfg.is_standstill_available;
    odom_ext_cfg_res->is_warning_dr_dir_available = (bool_T)odot_cfg->ext_veh_cfg.is_warn_dir_available;
}
#endif

/** \todo dummy implementation tbr in future! */
void DAPM_TimrLock(void)
{
    /* enter Exclusive Area */

}

/** \todo dummy implementation tbr in future! */
void DAPM_TimrUnlock(void)
{
    /* exit Exclusive Area */

}

#if (F_DAS_ERRT_1 == F_DAS_ON)
bool_T DAPM_SvcInitializeErrt(struct DAPM_svc_errt_data_S *errt_data, enum ERRT_error_handle_level_E error_level)
{
    struct ERRT_config_S temp_errt_config;
    bool_T ret_val = TRUE;
    XDAPM_ASSERT(errt_data != NULL);
    temp_errt_config.max_error_num = DAPM_LOC_ERRT_ENTRIES;
    temp_errt_config.cfg_error_threshold_level = error_level;
    temp_errt_config.cfg_error_assert_level = ERRT_HANDLE_OFF;
    temp_errt_config.cfg_compare_errors = TRUE;
    temp_errt_config.cfg_overwrite_unrecognized_errs = FALSE;
    if (ERRT_Create(&errt_data->errt_instance, errt_data->errt_buffer, &temp_errt_config)
            == FALSE)
    {
        ret_val = FALSE;
    }
#  ifdef DAPM_SEND_ZPY_DATA
    temp_errt_config.max_error_num = ERRT_ZPY_MAX_NUM_ERRTS;
    if (ERRT_Create(&errt_data->errt_instance_zpy, errt_data->errt_buffer_zpy, &temp_errt_config)
            == FALSE)
    {
        ret_val = FALSE;
    }
#  endif
    return ret_val;
}

#  ifdef DAPM_SEND_ZPY_DATA
void DAPM_SvcFillZpyErrtData(struct ERRT_zipy_data_S *zpy_errt_data, struct ERRT_error_ctrl_S *errt_instance_zpy)
{
    bool_T more_errt_available = TRUE;

    XDAPM_ASSERT(zpy_errt_data != NULL);
    XDAPM_ASSERT(errt_instance_zpy != NULL);

    zpy_errt_data->num_zipy_errts = 0;
    zpy_errt_data->max_num_zipy_errts = ERRT_ZPY_MAX_NUM_ERRTS;
    while ((zpy_errt_data->num_zipy_errts < ERRT_ZPY_MAX_NUM_ERRTS) && (more_errt_available != FALSE))
    {
        if (ERRT_GetOldestNotProcessedError(errt_instance_zpy,
            &zpy_errt_data->zipy_errts[zpy_errt_data->num_zipy_errts]) != FALSE)
        {
            zpy_errt_data->num_zipy_errts++;
        }
        else
        {
            more_errt_available = FALSE;
        }
    }
}
#  endif
#endif

/**
 * SM_DAPM_State_Valid
 * Should be called after uls/fun/vct update, it update the dapm fusa flags according the submodule flags
 * \param[in] state_obj the current state object of uls, vct or fun.
 * \param[in] submodule_states the vector of state_obj of submodule that have been updated.
 * \param[in] submodule_states_size size of the submodule_states.
 *
 * \return \li \c TRUE if Safety fault is detected / Safety is compromised, \li \c FALSE No safety fault / Safety is ok.
 */
bool_T DAPM_SvcUpdateSafetyFlag(struct DAPM_state_data_S *state_obj,
        const struct DAPM_state_data_S *submodule_states, u8 submodule_states_size)
{
    u8 i;
    bool_T safety_flag_tmp = FALSE;

    XDAPM_ASSERT(state_obj != NULL);
    /* submodule_states NULL and submodule_states_size zero are valid parameters values */
    XDAPM_ASSERT(((submodule_states == NULL) && (submodule_states_size != 0)) == FALSE);

    /* SM_DAPM_State_Valid Mechanism 1, for dapm block*/
    if ((state_obj->state != DAPM_STATE_OFF) && (state_obj->state != DAPM_STATE_ERROR) &&
        (state_obj->state != DAPM_STATE_STANDBY) &&
        (state_obj->state != DAPM_STATE_UPDATING) && (state_obj->state != DAPM_STATE_SHUTDOWN))
    {
        safety_flag_tmp = TRUE;
        state_obj->state = DAPM_STATE_ERROR;
        XDAPM_ASSERT(FALSE);
    }

    /* SM_18_DAPM_State_Valid Mechanism 2, for dapm block*/
    if ( !( (state_obj->state == DAPM_STATE_ERROR) || (state_obj->state == DAPM_STATE_SHUTDOWN) ) && (state_obj->error_code != CAPP_ERR_NONE) )
    {
        safety_flag_tmp = TRUE;
        state_obj->state = DAPM_STATE_ERROR;
        XDAPM_ASSERT(FALSE);
    }
    /*check the dapm (uls/vct/fun) state_obj*/
    if (state_obj->state == DAPM_STATE_ERROR)
    {
        safety_flag_tmp = TRUE;
        XDAPM_ASSERT(FALSE);
    }
    /*parse the submodule state_obj*/
    for (i = 0; (i < submodule_states_size) && (safety_flag_tmp == FALSE); i++)
    {
        if ((submodule_states[i].safety_flag != FALSE) ||(submodule_states[i].state == DAPM_STATE_ERROR))
        {
            safety_flag_tmp = TRUE;
        }

        /* SM_DAPM_Is_Safety_Fault_Detected_Valid (SM_63) */
        if ((submodule_states[i].safety_flag != FALSE) && (submodule_states[i].safety_flag != TRUE))
        {
            safety_flag_tmp = TRUE;
        }

        /* SM_DAPM_State_Valid Mechanism 2, for sub system*/
        if ((submodule_states[i].state != DAPM_STATE_ERROR) && (submodule_states[i].error_code != CAPP_ERR_NONE))
        {
            safety_flag_tmp = TRUE;
        }
    }

    if (safety_flag_tmp != FALSE)
    {
        state_obj->safety_flag = TRUE;
    }

    return safety_flag_tmp;
}

u8 DAPM_SvcConvertSensorSrcFilter(const struct DAPM_sensor_src_filter_S sen_src_filter)
{
    u8 src_filt_mask=0;

    if (sen_src_filter.min_sources != 0)
    {
#if (F_DAS_MAP_STA_ULS_1 == F_DAS_ON)
        if (sen_src_filter.is_uls_relevant == 1)
        {
            src_filt_mask |= 1<<0;
        }
#endif
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)
        if (sen_src_filter.is_cam_3dod_relevant == 1)
        {
            src_filt_mask |= 1<<1;
        }
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
        if (sen_src_filter.is_cam_pd_relevant == 1)
        {
            src_filt_mask |= 1<<2;
        }
#endif
#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)
        if (sen_src_filter.is_radar_relevant == 1)
        {
            src_filt_mask |= 1<<3;
        }
#endif
#if (F_DAS_MAP_STA_LIDAR_FEAT_1 == F_DAS_ON)
        if (sen_src_filter.is_scala_relevant == 1)
        {
            src_filt_mask |= 1<<4;
        }
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
        if (sen_src_filter.is_cam_cnn_curb_relevant == 1)
        {
            src_filt_mask |= 1<<6;
        }
#endif
    }
    return src_filt_mask;
}


#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON)
bool_T DAPM_SvcVehInSafetyCheck(const struct DAPM_veh_input_S *veh_in,
        const struct ODOC_common_input_S *odot_common_input)
{
    bool_T ret_val = TRUE;

    XDAPM_ASSERT(odot_common_input != NULL);
    XDAPM_ASSERT(veh_in != NULL);

    /* SM_DAPM_Gear_Level_Pos_Valid */
    if ((odot_common_input->gear_lever_pos != CAPP_GLP_UNKNOWN) &&
        (odot_common_input->gear_lever_pos != CAPP_GLP_POS_IN_BETWEEN) &&
        (odot_common_input->gear_lever_pos != CAPP_GLP_POSITION_P) &&
        (odot_common_input->gear_lever_pos != CAPP_GLP_POSITION_R) &&
        (odot_common_input->gear_lever_pos != CAPP_GLP_POSITION_N) &&
        (odot_common_input->gear_lever_pos != CAPP_GLP_POSITION_D))
    {
        ret_val = FALSE;
    }

    /* SM_DAPM_outside_temperature_deg_Valid */
    if (odot_common_input->air_temperature.valid != FALSE)
    {
        if ((odot_common_input->air_temperature.outside_temperature_deg_cels < LOC_OUTSIDE_TEMP_DEG_MIN) ||
            (odot_common_input->air_temperature.outside_temperature_deg_cels > LOC_OUTSIDE_TEMP_DEG_MAX))
        {
            ret_val = FALSE;
        }
    }

    /* SM_DAPM_Boolean_Inputs_RangeCheck */
    if ((veh_in->is_left_door_opened != TRUE) &&
        (veh_in->is_left_door_opened != FALSE))
    {
        ret_val = FALSE;
    }

    if ((veh_in->is_right_door_opened != TRUE) &&
        (veh_in->is_right_door_opened != FALSE))
    {
        ret_val = FALSE;
    }

    if ((veh_in->is_trailer_attached != TRUE) &&
        (veh_in->is_trailer_attached != FALSE))
    {
        ret_val = FALSE;
    }

    if ((veh_in->is_trailer_coupling_installed != TRUE) &&
        (veh_in->is_trailer_coupling_installed != FALSE))
    {
        ret_val = FALSE;
    }
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON))
    if ((veh_in->is_wet_street_detected != TRUE) &&
        (veh_in->is_wet_street_detected != FALSE))
    {
        ret_val = FALSE;
    }
#endif

    if ((odot_common_input->brake_intervention.valid != TRUE) &&
        (odot_common_input->brake_intervention.valid != FALSE))
    {
        ret_val = FALSE;
    }

    if ((odot_common_input->brake_intervention.is_active != TRUE) &&
        (odot_common_input->brake_intervention.is_active != FALSE))
    {
        ret_val = FALSE;
    }

    return ret_val;
}
#endif

