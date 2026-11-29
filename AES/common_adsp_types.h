#ifndef I_COMMON_ADSP_TYPES_H
#define I_COMMON_ADSP_TYPES_H

#include <QRegularExpression>

#include "TestCaseLib.h"
#include "adsp_dbg_signals.h"
#include "adsp_signals.h"
#include "AdspEnum.h"

enum ALFU_speed_range_E
{
    ALFU_SR_NONE = 0,
    ALFU_SR_LOW = 1,
    ALFU_SR_HIGH = 2
};

/**
 * \brief LCS HMI states
 */
enum ALFU_lcs_hmi_state_E
{
    ALFU_LCS_HS_LAMP_BULB_CHECK = 0,
    ALFU_LCS_HS_MAIN_SW_OFF = 1,
    ALFU_LCS_HS_SW_OFF = 2,
    ALFU_LCS_HS_HIGH_TEMP = 3,
    ALFU_LCS_HS_SUSPEND = 4,
    ALFU_LCS_HS_READY = 5,
    ALFU_LCS_HS_READY_BEEP = 6,
    ALFU_LCS_HS_RUN = 7,
    ALFU_LCS_HS_RUN_BEEP = 8,
    ALFU_LCS_HS_INDICATION = 9,
    ALFU_LCS_HS_LOWCONTROL = 10,
    ALFU_LCS_HS_CAMERA_TEMP = 11,
    ALFU_LCS_HS_CAMERA_TEMP_FA = 12,
    ALFU_LCS_HS_CAMERA_TEMP_FD = 13,
    ALFU_LCS_HS_CAMERA_BLOCKED = 14,
    ALFU_LCS_HS_CAMERA_BLOCKED_FA = 15,
    ALFU_LCS_HS_CAMERA_BLOCKED_FD = 16,
    ALFU_LCS_HS_VSA_OFF = 17,
    ALFU_LCS_HS_VSA_OFF_SW_ON = 18,
    ALFU_LCS_HS_LEVEL_1_FAIL = 19,
    ALFU_LCS_HS_FAIL_TWICE_BEEP = 20,
    ALFU_LCS_HS_FAIL_LONG_BEEP = 21,
    ALFU_LCS_HS_HIGHER_LEVEL_FAIL = 22,
    ALFU_LCS_HS_FAIL_BEEP = 23,
    ALFU_LCS_HS_SERVICE = 24
};

/**
 * \brief LKA HMI States
 */
enum ALFU_lka_hmi_state_E
{
    ALFU_LKA_HS_START_UP = 0, /* Default value */
    ALFU_LKA_HS_SW_OFF = 1,
    ALFU_LKA_HS_SUSPEND = 2,
    ALFU_LKA_HS_HAPTIC_INFO_STR_INFO = 3,
    ALFU_LKA_HS_PRE_CONTROL = 4,
    ALFU_LKA_HS_ELK = 5,
    ALFU_LKA_HS_INDICATION_READY = 6,
    ALFU_LKA_HS_CAMERA_HIGH_TEMP = 7,
    ALFU_LKA_HS_CAMERA_DIRTY = 8,
    ALFU_LKA_HS_LOW_CONTROL = 9,
    ALFU_LKA_HS_VSA_MID_REQUEST_VSA_OFF = 10,
    ALFU_LKA_HS_VSA_OFF_RDM_SW_ON = 11,
    ALFU_LKA_HS_SERVICE_MODE = 12,
    ALFU_LKA_HS_FAIL_STATE = 13,
    ALFU_LKA_HS_SS_MODE = 14,
    ALFU_LKA_HS_INGNITION_OFF = 15,
    ALFU_LKA_HS_LOW_PRIORITY = 16
};

/**
 * \brief Enumeration to represent the ACC target modes.
 *
 * \verification
 * \vrevw
 */
enum TRAC_acc_target_mode_E
{
    /** \brief No ACC target mode is active. */
    TRAC_ACCTM_INACTIVE,
    /** \brief Deceleration during follow mode. */
    TRAC_ACCTM_DECEL_FOLLOW,
    /** \brief Acceleration during follow mode. */
    TRAC_ACCTM_ACCEL_FOLLOW,
    /** \brief Stopping mode. */
    TRAC_ACCTM_STOPPING,
    /** \brief Approach static mode. */
    TRAC_ACCTM_APPROACH_STATIC,
    /** \brief Starting mode. */
    TRAC_ACCTM_STARTING,
    /** \brief New target mode. */
    TRAC_ACCTM_NEW_TRGT,
    /** \brief Ego lane change mode. */
    TRAC_ACCTM_EGO_LN_CHNG,
    /** \brief Steady follow mode. */
    TRAC_ACCTM_STEADY_FOLLOW,
    /** \brief Cut out without target mode. */
    TRAC_ACCTM_CUTOUT_WO_TRGT,
    /** \brief Cut out without target mode. */
    TRAC_ACCTM_LOW_AGE,
    /** \brief Avoid acceleration mode. */
    TRAC_ACCTM_AVOID_ACCEL
};

enum TRAC_curve_state_E
{
    /** \brief Disabled state */
    CURVE_DISABLED = 0,
    /** \brief IDLE state */
    CURVE_IDLE,
    /** \brief Deceleration ongoing */
    CURVE_DECEL,
    /** \brief No acceleration or deceleration in the curve */
    CURVE_STEADY,
    /** \brief Acceleration at the curve entry */
    START_OF_CURVE_ACCEL,
    /** \brief Acceleration at the end of the curve */
    END_OF_CURVE_ACCEL
};

enum TRAC_undertake_prev_mode_E
{
    /** \brief No undertake prevention mode is active. */
    TRAC_UTP_NONE,
    /** \brief Undertake prevention planning is active. */
    TRAC_UTP_PLAN,
    /** \brief Undertake prevention is following the undertake target in steady mode. */
    TRAC_UTP_STEADY,
    /** \brief Undertake prevention is following a decelerating undertake target. */
    TRAC_UTP_DDF,
    /** \brief Undertake prevention is following an accelerating undertake target. */
    TRAC_UTP_ADF
};

enum LAAP_dshil_state_E
{
    LAAP_DSS_UNAVAILABLE = 0,
    LAAP_DSS_AVAILABLE = 1,
    LAAP_DSS_ACTIVE = 2,
};

enum TRAC_overtake_pre_boost_state_E
{
    TRAC_OPB_DISABLE = 0,
    TRAC_OPB_ACTIVE = 1,
    TRAC_OPB_RELEASE = 2,
};
#if (HODL_W_ENABLE == F_DAS_ON)
QString FRT_GetEnumName(const enum CASP_friction_source_status_E value)
{
    QString ret_val;
    QMap<enum CASP_friction_source_status_E, QString> name_list;
    name_list[CASP_FSS_CURRENT_RLS]  = QString("CASP_FSS_CURRENT_RLS");
    name_list[CASP_FSS_PREVIOUS_RLS] = QString("CASP_FSS_PREVIOUS_RLS");
    name_list[CASP_FSS_NVM]          = QString("CASP_FSS_NVM");
    name_list[CASP_FSS_FACTORY]      = QString("CASP_FSS_FACTORY");

    ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

    ret_val.remove(QRegularExpression("^CASP_[A-Z0-9]+_"));

    return ret_val;
}
#endif
QString FRT_GetEnumName(const enum ALFU_speed_range_E value)
{
    QString ret_val;
    QMap<enum ALFU_speed_range_E, QString> name_list;
    name_list[ALFU_SR_NONE] = QString("ALFU_SR_NONE");
    name_list[ALFU_SR_LOW]  = QString("ALFU_SR_LOW");
    name_list[ALFU_SR_HIGH] = QString("ALFU_SR_HIGH");
    
    ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

    ret_val.remove(QRegularExpression("^ALFU_[A-Z0-9]+_"));

    return ret_val;
}

QString FRT_GetEnumName(const enum ALFU_lcs_hmi_state_E value)
{
    QString ret_val;
    QMap<enum ALFU_lcs_hmi_state_E, QString> name_list;
    name_list[ALFU_LCS_HS_LAMP_BULB_CHECK] = QString("ALFU_LCS_HS_LAMP_BULB_CHECK");
    name_list[ALFU_LCS_HS_MAIN_SW_OFF] = QString("ALFU_LCS_HS_MAIN_SW_OFF");
    name_list[ALFU_LCS_HS_SW_OFF] = QString("ALFU_LCS_HS_SW_OFF");
    name_list[ALFU_LCS_HS_HIGH_TEMP] = QString("ALFU_LCS_HS_HIGH_TEMP");
    name_list[ALFU_LCS_HS_SUSPEND] = QString("ALFU_LCS_HS_SUSPEND");
    name_list[ALFU_LCS_HS_READY] = QString("ALFU_LCS_HS_READY");
    name_list[ALFU_LCS_HS_READY_BEEP] = QString("ALFU_LCS_HS_READY_BEEP");
    name_list[ALFU_LCS_HS_RUN] = QString("ALFU_LCS_HS_RUN");
    name_list[ALFU_LCS_HS_RUN_BEEP] = QString("ALFU_LCS_HS_RUN_BEEP");
    name_list[ALFU_LCS_HS_INDICATION] = QString("ALFU_LCS_HS_INDICATION");
    name_list[ALFU_LCS_HS_LOWCONTROL] = QString("ALFU_LCS_HS_LOWCONTROL");
    name_list[ALFU_LCS_HS_CAMERA_TEMP] = QString("ALFU_LCS_HS_CAMERA_TEMP");
    name_list[ALFU_LCS_HS_CAMERA_TEMP_FA] = QString("ALFU_LCS_HS_CAMERA_TEMP_FA");
    name_list[ALFU_LCS_HS_CAMERA_TEMP_FD] = QString("ALFU_LCS_HS_CAMERA_TEMP_FD");
    name_list[ALFU_LCS_HS_CAMERA_BLOCKED] = QString("ALFU_LCS_HS_CAMERA_BLOCKED");
    name_list[ALFU_LCS_HS_CAMERA_BLOCKED_FA] = QString("ALFU_LCS_HS_CAMERA_BLOCKED_FA");
    name_list[ALFU_LCS_HS_CAMERA_BLOCKED_FD] = QString("ALFU_LCS_HS_CAMERA_BLOCKED_FD");
    name_list[ALFU_LCS_HS_VSA_OFF] = QString("ALFU_LCS_HS_VSA_OFF");
    name_list[ALFU_LCS_HS_VSA_OFF_SW_ON] = QString("ALFU_LCS_HS_VSA_OFF_SW_ON");
    name_list[ALFU_LCS_HS_LEVEL_1_FAIL] = QString("ALFU_LCS_HS_LEVEL_1_FAIL");
    name_list[ALFU_LCS_HS_FAIL_TWICE_BEEP] = QString("ALFU_LCS_HS_FAIL_TWICE_BEEP");
    name_list[ALFU_LCS_HS_FAIL_LONG_BEEP] = QString("ALFU_LCS_HS_FAIL_LONG_BEEP");
    name_list[ALFU_LCS_HS_HIGHER_LEVEL_FAIL] = QString("ALFU_LCS_HS_HIGHER_LEVEL_FAIL");
    name_list[ALFU_LCS_HS_FAIL_BEEP] = QString("ALFU_LCS_HS_FAIL_BEEP");
    name_list[ALFU_LCS_HS_SERVICE] = QString("ALFU_LCS_HS_SERVICE");

    ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

    ret_val.remove(QRegularExpression("^ALFU_[A-Z0-9]+_"));

    return ret_val;
}

QString FRT_GetEnumName(const enum ALFU_lka_hmi_state_E value)
{
    QString ret_val;
    QMap<enum ALFU_lka_hmi_state_E, QString> name_list;
    name_list[ALFU_LKA_HS_START_UP] = QString("ALFU_LKA_HS_START_UP");
    name_list[ALFU_LKA_HS_SW_OFF]  = QString("ALFU_LKA_HS_SW_OFF");
    name_list[ALFU_LKA_HS_SUSPEND] = QString("ALFU_LKA_HS_SUSPEND");
    name_list[ALFU_LKA_HS_HAPTIC_INFO_STR_INFO] = QString("ALFU_LKA_HS_HAPTIC_INFO_STR_INFO");
    name_list[ALFU_LKA_HS_PRE_CONTROL]  = QString("ALFU_LKA_HS_PRE_CONTROL");
    name_list[ALFU_LKA_HS_ELK] = QString("ALFU_LKA_HS_ELK");
    name_list[ALFU_LKA_HS_INDICATION_READY] = QString("ALFU_LKA_HS_INDICATION_READY");
    name_list[ALFU_LKA_HS_CAMERA_HIGH_TEMP]  = QString("ALFU_LKA_HS_CAMERA_HIGH_TEMP");
    name_list[ALFU_LKA_HS_CAMERA_DIRTY] = QString("ALFU_LKA_HS_CAMERA_DIRTY");
    name_list[ALFU_LKA_HS_LOW_CONTROL] = QString("ALFU_LKA_HS_LOW_CONTROL");
    name_list[ALFU_LKA_HS_VSA_MID_REQUEST_VSA_OFF]  = QString("ALFU_LKA_HS_VSA_MID_REQUEST_VSA_OFF");
    name_list[ALFU_LKA_HS_VSA_OFF_RDM_SW_ON] = QString("ALFU_LKA_HS_VSA_OFF_RDM_SW_ON");
    name_list[ALFU_LKA_HS_SERVICE_MODE] = QString("ALFU_LKA_HS_SERVICE_MODE");
    name_list[ALFU_LKA_HS_FAIL_STATE]  = QString("ALFU_LKA_HS_FAIL_STATE");
    name_list[ALFU_LKA_HS_SS_MODE] = QString("ALFU_LKA_HS_SS_MODE");
    name_list[ALFU_LKA_HS_INGNITION_OFF] = QString("ALFU_LKA_HS_INGNITION_OFF");
    name_list[ALFU_LKA_HS_LOW_PRIORITY]  = QString("ALFU_LKA_HS_LOW_PRIORITY");

    ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

    ret_val.remove(QRegularExpression("^ALFU_[A-Z0-9]+_"));

    return ret_val;
}

#if (TRAC_W_ENABLE == F_DAS_ON)
    QString FRT_GetEnumName(const enum TRAC_acc_target_mode_E value)
    {
        QString ret_val;
        QMap<enum TRAC_acc_target_mode_E, QString> name_list;
        name_list[TRAC_ACCTM_INACTIVE] = QString("TRAC_ACCTM_INACTIVE");
        name_list[TRAC_ACCTM_DECEL_FOLLOW] = QString("TRAC_ACCTM_DECEL_FOLLOW");
        name_list[TRAC_ACCTM_ACCEL_FOLLOW] = QString("TRAC_ACCTM_ACCEL_FOLLOW");
        name_list[TRAC_ACCTM_STOPPING] = QString("TRAC_ACCTM_STOPPING");
        name_list[TRAC_ACCTM_APPROACH_STATIC] = QString("TRAC_ACCTM_APPROACH_STATIC");
        name_list[TRAC_ACCTM_STARTING] = QString("TRAC_ACCTM_STARTING");
        name_list[TRAC_ACCTM_NEW_TRGT] = QString("TRAC_ACCTM_NEW_TRGT");
        name_list[TRAC_ACCTM_EGO_LN_CHNG] = QString("TRAC_ACCTM_EGO_LN_CHNG");
        name_list[TRAC_ACCTM_STEADY_FOLLOW] = QString("TRAC_ACCTM_STEADY_FOLLOW");
        name_list[TRAC_ACCTM_CUTOUT_WO_TRGT] = QString("TRAC_ACCTM_CUTOUT_WO_TRGT");

        ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

        ret_val.remove(QRegularExpression("^TRAC_[A-Z0-9]+_"));

        return ret_val;
    }

    QString FRT_GetEnumName(const enum TRAC_curve_state_E value)
    {
        QString ret_val;
        QMap<enum TRAC_curve_state_E, QString> name_list;
        name_list[CURVE_DISABLED] = QString("CURVE_DISABLED");
        name_list[CURVE_IDLE] = QString("CURVE_IDLE");
        name_list[CURVE_DECEL] = QString("CURVE_DECEL");
        name_list[CURVE_STEADY] = QString("CURVE_STEADY");
        name_list[START_OF_CURVE_ACCEL] = QString("START_OF_CURVE_ACCEL");
        name_list[END_OF_CURVE_ACCEL] = QString("END_OF_CURVE_ACCEL");

        ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

        ret_val.remove(QRegularExpression("^TRAC_[A-Z0-9]+_"));

        return ret_val;
    }

    QString FRT_GetEnumName(const enum TRAC_undertake_prev_mode_E value) 
    {
        QString ret_val;
        QMap<enum TRAC_undertake_prev_mode_E, QString> name_list;
        name_list[TRAC_UTP_NONE] = QString("TRAC_UTP_NONE");
        name_list[TRAC_UTP_PLAN] = QString("TRAC_UTP_PLAN");
        name_list[TRAC_UTP_STEADY] = QString("TRAC_UTP_STEADY");
        name_list[TRAC_UTP_DDF] = QString("TRAC_UTP_DDF");
        name_list[TRAC_UTP_ADF] = QString("TRAC_UTP_ADF");

        ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

        ret_val.remove(QRegularExpression("^TRAC_[A-Z0-9]+_"));

        return ret_val;
    }

    QString FRT_GetEnumName(const enum TRAC_overtake_pre_boost_state_E value) 
    {
        QString ret_val;
        QMap<enum TRAC_overtake_pre_boost_state_E, QString> name_list;
        name_list[TRAC_OPB_DISABLE] = QString("TRAC_OPB_DISABLE");
        name_list[TRAC_OPB_ACTIVE] = QString("TRAC_OPB_ACTIVE");
        name_list[TRAC_OPB_RELEASE] = QString("TRAC_OPB_RELEASE");

        ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

        ret_val.remove(QRegularExpression("^TRAC_[A-Z0-9]+_"));

        return ret_val;
    }
#endif /* (TRAC_W_ENABLE == F_DAS_ON) */

    QString FRT_GetEnumName(const enum LAAP_dshil_state_E value)
    {
        QString ret_val;
        QMap<enum LAAP_dshil_state_E, QString> name_list;
        name_list[LAAP_DSS_UNAVAILABLE] = QString("LAAP_DSS_UNAVAILABLE");
        name_list[LAAP_DSS_AVAILABLE] = QString("LAAP_DSS_AVAILABLE");
        name_list[LAAP_DSS_ACTIVE] = QString("LAAP_DSS_ACTIVE");

        ret_val = name_list.value(value, QString("INVALID VALUE - %1").arg(value));

        ret_val.remove(QRegularExpression("^LAAP_[A-Z0-9]+_"));

        return ret_val;
    }

#endif /*I_COMMON_ADSP_TYPES_H*/