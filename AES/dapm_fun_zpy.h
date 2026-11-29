#ifndef I_DAPM_FUN_ZPY_H
#define I_DAPM_FUN_ZPY_H

#include "dapm_typ.h"
#include "capp.h"
#include "errt.h"
#if F_DAS_SUPP_GNSS_1 == F_DAS_ON
#include "gnss.h"
#endif
#include "gl2d_types.h"

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
#define DAPM_ZPY_MAX_NUM_CONTOUR_PTS 10

/* specifies a call to park in activation. */
#define DAPM_ACT_PARK_IN (1UL << 0)
/* specifies aa call to park out activation. */
#define DAPM_ACT_PARK_OUT (1UL << 1)
/* specifies a call to undo parking activation. */
#define DAPM_ACT_UNDO_PARKING (1UL << 2)
/* specifies a call to exploration activation */
#define DAPM_ACT_EXPLORATION_MODE (1UL << 3)
/* specifies a call to undo exploration activation. */
#define DAPM_ACT_UNDO_EXPLORATION (1UL << 4)
/* specifies a call to advanced exploration activation */
#define DAPM_ACT_ADVANCED_EXPLORATION (1UL << 5)
/* specifies a call to path follow activation */
#define DAPM_ACT_PATH_FOLLOW (1UL << 6)
/* specifies a call to back drive assist activation. */
#define DAPM_ACT_BACK_DRIVE_ASSIST (1UL << 7)
/* specifies a call to trailer assist activation. */
#define DAPM_ACT_TRAILER_ASSIST (1UL << 8)
/* specifies a call to park4u home activation. */
#define DAPM_ACT_P4UHOME (1UL << 9)
/* specifies a call to park4u home using external slam data activation. */
#define DAPM_ACT_P4UHOME_EXT_SLAM (1UL << 10)
/* specifies a call to interrupt any active maneuver. */
#define DAPM_ACT_INTERRUPT_MANEUVER (1UL << 11)
/* specifies a call to resume previously interrupted active maneuver */
#define DAPM_ACT_RESUME_MANEUVER (1UL << 12)
/* specifies a call to abort an active park maneuver */
#define DAPM_ACT_ABORT_MANEUVER (1UL << 13)
/* specifies a call to finish any active maneuver. */
#define DAPM_ACT_FINISH_MANEUVER (1UL << 14)
/* specifies a call to NVM_PROP_PARK_OUT_DATA. */
#define  DAPM_GET_NVM_PROP_PARK_OUT_DATA (1UL << 15)
/* specifies a call to NVM_TRAILER_WB_DATA. */
#define  DAPM_GET_NVM_TRAILER_WB_DATA (1UL << 16)
/* specifies a call toNVM_BDA_DATA. */
#define  DAPM_GET_NVM_BDA_DATA (1UL << 17)

#define  DAPM_GET_NVM_P4UHOME_TRAJECTORY (1UL << 18)

#define  DAPM_GET_NVM_P4UHOME_STATUS (1UL << 19)

#define  DAPM_SET_NVM_PROP_PARK_OUT_DATA (1UL << 20)

#define  DAPM_SET_NVM_TRAILER_WB_DATA (1UL << 21)

#define  DAPM_SET_NVM_BDA_DATA (1UL << 22)

#define  DAPM_SET_NVM_P4UHOME_TRAJECTORY (1UL << 23)

#define  DAPM_SET_NVM_P4UHOME_STATUS (1UL << 24)

#define  DAPM_PREPARE_BDA_NVM_DATA  (1UL << 25)

#define  DAPM_ACT_EXT_MAN (1UL << 26)

#define DAPM_GET_NVM_EFEX_DATA (1UL << 27)








/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/
/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

enum DAPM_FunID_E
{
    DAPM_FID_DAPM_AbortManeuver = 0,
    DAPM_FID_DAPM_ActivateAdvancedExploration = 1,
    DAPM_FID_DAPM_ActivateBackDriveAssist = 2,
    DAPM_FID_DAPM_ActivateDemoSlotMode = 3,
    DAPM_FID_DAPM_ActivateExploration = 4,
    DAPM_FID_DAPM_ActivateExtManeuver = 5,
    DAPM_FID_DAPM_ActivatePark4UHome = 6,
    DAPM_FID_DAPM_ActivatePark4UHomeExtSlamMe = 7,
    DAPM_FID_DAPM_ActivateParkIn = 8,
    DAPM_FID_DAPM_ActivateParkOut = 9,
    DAPM_FID_DAPM_ActivatePathFollowOnExtPath = 10,
    DAPM_FID_DAPM_ActivateTrailerBacking = 11,
    DAPM_FID_DAPM_ActivateTrailerHitching = 12,
    DAPM_FID_DAPM_ActivateUndoExploration = 13,
    DAPM_FID_DAPM_ActivateUndoParking = 14,
    DAPM_FID_DAPM_AreParkOutSlotsScanned = 15,
    DAPM_FID_DAPM_ColFillContourZipyData = 16,
    DAPM_FID_DAPM_ConfigureZipy2Streams = 17,
    DAPM_FID_DAPM_ConvertSectorDistanceToCm = 18,
    DAPM_FID_DAPM_DeleteExternalGoal = 19,
    DAPM_FID_DAPM_DeletePark4UHomePaths = 20,
    DAPM_FID_DAPM_DisablePark4UHDemoMode = 21,
    DAPM_FID_DAPM_EnableCorrectiveSteering = 22,
    DAPM_FID_DAPM_EnableLineMarkSlotDet = 23,
    DAPM_FID_DAPM_EnableMapViewClusters = 24,
    DAPM_FID_DAPM_EnablePark4UHomeDemoMode = 25,
    DAPM_FID_DAPM_EnableRearSideWarningTrailer = 26,
    DAPM_FID_DAPM_FinishManeuver = 27,
    DAPM_FID_DAPM_ForceManGearChange = 28,
    DAPM_FID_DAPM_FreezeSlotByID = 29,
    DAPM_FID_DAPM_FunFinishTask1AndReturn = 30,
    DAPM_FID_DAPM_GetAbsMaxAvailHitchAngU16f = 31,
    DAPM_FID_DAPM_GetActionPoints = 32,
    DAPM_FID_DAPM_GetActivateManeuverStatus = 33,
    DAPM_FID_DAPM_GetActiveGoalPosition = 34,
    DAPM_FID_DAPM_GetActiveManeuver = 35,
    DAPM_FID_DAPM_GetActiveManeuverTrajectory = 36,
    DAPM_FID_DAPM_GetAllSectorDistances = 37,
    DAPM_FID_DAPM_GetAutoChooseResult = 38,
    DAPM_FID_DAPM_GetBdaOptions = 39,
    DAPM_FID_DAPM_GetBdaRecordStatus = 40,
    DAPM_FID_DAPM_GetCarInsideSlotId = 41,
    DAPM_FID_DAPM_GetCloudParkSlot = 42,
    DAPM_FID_DAPM_GetCollPointDistToStop = 43,
    DAPM_FID_DAPM_GetCorrectiveSteeringInterventionLevel = 44,
    DAPM_FID_DAPM_GetCorrectiveSteeringRecommendedTurningRadius = 45,
    DAPM_FID_DAPM_GetCriticalPointDistToColl = 46,
    DAPM_FID_DAPM_GetCriticalPointDistToStop = 47,
    DAPM_FID_DAPM_GetExpStraightDistances = 48,
    DAPM_FID_DAPM_GetExplorationDrivenDistMm = 49,
    DAPM_FID_DAPM_GetFreezeInfo = 50,
    DAPM_FID_DAPM_GetFrozenParkSlotInfo = 51,
    DAPM_FID_DAPM_GetHitchAngSensorOffsetU16f = 52,
    DAPM_FID_DAPM_GetHmiPark4UHomePathById = 53,
    DAPM_FID_DAPM_GetHmiScene = 54,
    DAPM_FID_DAPM_GetHmiWaypointsPath = 55,
    DAPM_FID_DAPM_GetInfoSectAcoustRslt = 56,
    DAPM_FID_DAPM_GetLotCtrlMode = 57,
    DAPM_FID_DAPM_GetManeuverTireCurbDist = 58,
    DAPM_FID_DAPM_GetMaxRevHitchAngU16f = 59,
    DAPM_FID_DAPM_GetMinDistBumper = 60,
    DAPM_FID_DAPM_GetMinDistSpatialAlloc = 61,
    DAPM_FID_DAPM_GetMirrorFoldingRequest = 62,
    DAPM_FID_DAPM_GetNvmBdaData = 63,
    DAPM_FID_DAPM_GetNvmEfexData = 64,
    DAPM_FID_DAPM_GetNvmPark4UHomeStatus = 65,
    DAPM_FID_DAPM_GetNvmPark4UHomeTrajectory = 66,
    DAPM_FID_DAPM_GetNvmPropParkOutData = 67,
    DAPM_FID_DAPM_GetNvmTrailerWbData = 68,
    DAPM_FID_DAPM_GetObjCloudBroadcast = 69,
    DAPM_FID_DAPM_GetOperationAbortReason = 70,
    DAPM_FID_DAPM_GetOperationState = 71,
    DAPM_FID_DAPM_GetP4UHPathLengthById = 72,
    DAPM_FID_DAPM_GetP4UHStartEndFrames = 73,
    DAPM_FID_DAPM_GetPark4UHomeLocMode = 74,
    DAPM_FID_DAPM_GetPark4UHomeRecordStatus = 75,
    DAPM_FID_DAPM_GetPark4UHomeSlots = 76,
    DAPM_FID_DAPM_GetPark4UHomeTrajStatus = 77,
    DAPM_FID_DAPM_GetParkOutBasedOnParkIn = 78,
    DAPM_FID_DAPM_GetParkSlotInfo = 79,
    DAPM_FID_DAPM_GetPath = 80,
    DAPM_FID_DAPM_GetPauseReason = 81,
    DAPM_FID_DAPM_GetReplayStatus = 82,
    DAPM_FID_DAPM_GetSectReconfCfg = 83,
    DAPM_FID_DAPM_GetSectorAcousticalResult = 84,
    DAPM_FID_DAPM_GetSectorDistance = 85,
    DAPM_FID_DAPM_GetSectorDistanceType = 86,
    DAPM_FID_DAPM_GetSectorSpaCfg = 87,
    DAPM_FID_DAPM_GetSectorWarnElem = 88,
    DAPM_FID_DAPM_GetShortesDistToP4UHTraj = 89,
    DAPM_FID_DAPM_GetSlotById = 90,
    DAPM_FID_DAPM_GetSlotIdOfExtGoal = 91,
    DAPM_FID_DAPM_GetSlotSearchMode = 92,
    DAPM_FID_DAPM_GetSpatialAllocAndSectIdx = 93,
    DAPM_FID_DAPM_GetSpeakerCtrlValue = 94,
    DAPM_FID_DAPM_GetSpeakerDistanceCm = 95,
    DAPM_FID_DAPM_GetStepNumber = 96,
    DAPM_FID_DAPM_GetTireCurbDistanceInfo = 97,
    DAPM_FID_DAPM_GetTrailerBackingStraightModeAngleMaxU16f = 98,
    DAPM_FID_DAPM_GetTrailerBumperToHitchDistMm = 99,
    DAPM_FID_DAPM_GetTrailerEstState = 100,
    DAPM_FID_DAPM_GetTrailerHitchAngleU16f = 101,
    DAPM_FID_DAPM_GetTrailerHitchingDataPtr = 102,
    DAPM_FID_DAPM_GetTrailerWheelbaseMm = 103,
    DAPM_FID_DAPM_GetTubeCenterRotationPt = 104,
    DAPM_FID_DAPM_GetTubeInnerTurnPt = 105,
    DAPM_FID_DAPM_GetTubeOuterTurnPt = 106,
    DAPM_FID_DAPM_GetTubeRadiusCenter = 107,
    DAPM_FID_DAPM_GetTubeRadiusInner = 108,
    DAPM_FID_DAPM_GetTubeRadiusOuter = 109,
    DAPM_FID_DAPM_GetVehicleAndGoalPosition = 110,
    DAPM_FID_DAPM_InGoalShiftArea = 111,
    DAPM_FID_DAPM_InterruptManeuver = 112,
    DAPM_FID_DAPM_IsCtBorderReductionActive = 113,
    DAPM_FID_DAPM_IsCtrlSystemActiveAsReq = 114,
    DAPM_FID_DAPM_IsDemoSlotModeActive = 115,
    DAPM_FID_DAPM_IsGsrAreaOccupied = 116,
    DAPM_FID_DAPM_IsLatCtrlRequired = 117,
    DAPM_FID_DAPM_IsLongHighObjInSector = 118,
    DAPM_FID_DAPM_IsLotCtrlRequired = 119,
    DAPM_FID_DAPM_IsPathNew = 120,
    DAPM_FID_DAPM_IsPathToGoalExpected = 121,
    DAPM_FID_DAPM_IsPonrReached = 122,
    DAPM_FID_DAPM_IsRearAxleCtrlRequired = 123,
    DAPM_FID_DAPM_IsReverseGearIn = 124,
    DAPM_FID_DAPM_IsSectorAcoustWarnStratDt = 125,
    DAPM_FID_DAPM_IsSectorActive = 126,
    DAPM_FID_DAPM_IsSectorCritical = 127,
    DAPM_FID_DAPM_IsSectorCriticalOppDir = 128,
    DAPM_FID_DAPM_IsSectorScanned = 129,
    DAPM_FID_DAPM_IsTrailerBackingActivatable = 130,
    DAPM_FID_DAPM_IsTrailerHitchingActivatable = 131,
    DAPM_FID_DAPM_IsTrajectoryIdOccupied = 132,
    DAPM_FID_DAPM_IsUndoExplorationPossible = 133,
    DAPM_FID_DAPM_IsUndoPossible = 134,
    DAPM_FID_DAPM_MopFillContourZipyData = 135,
    DAPM_FID_DAPM_Park4UHomeDemoModeSetRelocFail = 136,
    DAPM_FID_DAPM_PreSelectP4UHomeTraj = 137,
    DAPM_FID_DAPM_PrepareBdaNvmData = 138,
    DAPM_FID_DAPM_ResetBdaTrajData = 139,
    DAPM_FID_DAPM_ResetP4UHomeTrajPreSelect = 140,
    DAPM_FID_DAPM_ResetSector = 141,
    DAPM_FID_DAPM_ResetSideAndScanState = 142,
    DAPM_FID_DAPM_ResetSlotsAndMeasurement = 143,
    DAPM_FID_DAPM_ResetTrailerCouplerPosition = 144,
    DAPM_FID_DAPM_ResumeManeuver = 145,
    DAPM_FID_DAPM_SetAdjustEnable = 146,
    DAPM_FID_DAPM_SetAutoChooseFilter = 147,
    DAPM_FID_DAPM_SetBdaActionPoint = 148,
    DAPM_FID_DAPM_SetBdaOptions = 149,
    DAPM_FID_DAPM_SetCVHitchUnderCoupler = 150,
    DAPM_FID_DAPM_SetDTCSafetyOffsetPedestriansFreedrive = 151,
    DAPM_FID_DAPM_SetExtGoal = 152,
    DAPM_FID_DAPM_SetExternPathForPathFollow = 153,
    DAPM_FID_DAPM_SetFishboneSlotDetMode = 154,
    DAPM_FID_DAPM_SetFlankBraking = 155,
    DAPM_FID_DAPM_SetHmiWaypointsMode = 156,
    DAPM_FID_DAPM_SetNvmBdaData = 157,
    DAPM_FID_DAPM_SetNvmEfexData = 158,
    DAPM_FID_DAPM_SetNvmPark4UHomeStatus = 159,
    DAPM_FID_DAPM_SetNvmPark4UHomeTrajectory = 160,
    DAPM_FID_DAPM_SetNvmPropParkOutData = 161,
    DAPM_FID_DAPM_SetNvmTrailerWbData = 162,
    DAPM_FID_DAPM_SetP4UHomeActionPoint = 163,
    DAPM_FID_DAPM_SetP4UHomeVehicleStates = 164,
    DAPM_FID_DAPM_SetPark4UHomeLocMode = 165,
    DAPM_FID_DAPM_SetSectReconfCfg = 166,
    DAPM_FID_DAPM_SetSlotSearchMode = 167,
    DAPM_FID_DAPM_SetTargetWaU16f = 168,
    DAPM_FID_DAPM_SetTrailerBackingStraightMode = 169,
    DAPM_FID_DAPM_SetTrailerCouplerPosition = 170,
    DAPM_FID_DAPM_SetTrailerOrientation = 171,
    DAPM_FID_DAPM_SetTrailerTargetHitchAngleU16 = 172,
    DAPM_FID_DAPM_SetVirtualBrakeTarget = 173,
    DAPM_FID_DAPM_SetVirtualPoints = 174,
    DAPM_FID_DAPM_SetVirtualWarnTarget = 175,
    DAPM_FID_DAPM_StartPark4UHomeRecord = 176,
    DAPM_FID_DAPM_StopPark4UHomeRecord = 177,
    DAPM_FID_DAPM_ThaGetOperationState = 178,
    DAPM_FID_DAPM_TransSideToAlignFrontSl = 179,
    DAPM_FID_DAPM_UnFreezeSlot = 180,
    DAPM_FID_DAPM_EnableTrailerForwardCorrectiveSteering = 181,
    DAPM_FID_COUNT
};

#define DAPM_ACT_BITMASK_WORDS ((DAPM_FID_COUNT + 31U) / 32U)

struct DAPM_zpy_contour_S
{
    struct GL2D_point_S real_contour_zpy[DAPM_ZPY_MAX_NUM_CONTOUR_PTS];
    struct GL2D_point_S safe_contour_zpy[DAPM_ZPY_MAX_NUM_CONTOUR_PTS];
};

enum DAPM_zpy_subsystems_E
{
    DAPM_ZPY_SS_ZPY1=0,
    DAPM_ZPY_SS_ZPY2,
    DAPM_ZPY_SS_FILA,
    DAPM_ZPY_SS_COLA,
    DAPM_ZPY_SS_PFLW,
    DAPM_ZPY_SS_MOPL,
    DAPM_ZPY_SS_VDIL,
    DAPM_ZPY_SS_SECT,
    DAPM_ZPY_SS_SECT_STATIC,
    DAPM_ZPY_SS_TCDW,
    DAPM_ZPY_SS_GMPS,
    DAPM_ZPY_SS_VTRM,
    DAPM_ZPY_SS_HMIH,
    DAPM_ZPY_SS_TANG,
    DAPM_ZPY_SS_THIA,
    DAPM_ZPY_SS_FUN,
    DAPM_ZPY_SS_OBJD,
    DAPM_ZPY_SS_ODOM,
    DAPM_ZPY_SS_DIDHFUN,
    DAPM_ZPY_SS_LFSH,
    DAPM_ZPY_SS_ADSP,
    DAPM_ZPY_MAX_NUM_subsystems
};

struct DAPM_zpy_subsystem_state_S
{
    struct DAPM_state_data_S subsysteme_state;
    u32 runtime;
};

struct DAPM_health_status_S
{
    struct DAPM_zpy_subsystem_state_S states[DAPM_ZPY_MAX_NUM_subsystems];
    u8 num_states;
    u8 max_num_states;
    struct ERRT_zipy_data_S errt_data;
    u32 fun_calltime;
    u32 fun_odom_timestamp_2us;
    u8 uls_out_fun_in_data_counter;
    u8 vct_out_fun_in_data_counter;
    u8 fun_out_vct_in_data_counter;
    u8 fun_out_uls_in_data_counter;
    u32 fun_exec_start_timestamp_2us;
    u8 lsms_deployment;
    u32 uls_meas_timestamp_2us;
    u8 dapm_fun_update_counter;
};

struct DAPM_zpy_maneuver_data_S
{
    struct DAPM_nvm_set_S nvm_set_trailer;
    struct DAPM_nvm_set_S nvm_set_pmo;
    struct DAPM_nvm_set_S nvm_set_bda;
    struct DAPM_nvm_set_S nvm_set_p4uhtraj;
    struct DAPM_nvm_set_S nvm_set_p4uhstat;
    struct DAPM_nvm_set_S nvm_set_efex;
    enum DAPM_slot_search_mode_E slot_search_mode;
    enum CAPP_operation_state_E operation_state;
    enum CAPP_pause_reason_E pause_reason;
    enum DAPM_active_operator_E active_operator;
    enum DAPM_active_maneuver_E active_maneuver;
    enum DAPM_operation_abort_reason_E operation_abort_reason;
    enum DAPM_activation_status_E activation_status;
    u32 activation_bitmask[DAPM_ACT_BITMASK_WORDS];
    enum CAPP_maneuver_strategy_E frozen_ms;
    bool_T is_ctrl_sys_active;
    struct DAPM_zpy_contour_S contour_data;
    struct GL2D_point_S critical_point_dtc; //output of DAPM_GetCriticalPointDistToColl
    u8 frozen_slot_id;
    u8 nvm_p4uh_traj_id;
    u8 invalid_traj_id_call_cnt;
    u8 cloud_slot_counter;
    u8 cloud_slot_id;
    bool_T cloud_slot_result;
    bool_T req_lat_ctrl_active;
    bool_T req_lot_ctrl_active;
    bool_T req_rear_axle_ctrl;
    bool_T is_sensor_reprog_allowd;

};

struct DAPM_zpy_vct_data_S
{
    u32 vctl_runtime;
    u32 didh_vct_runtime;
    u32 vct_runtime_1;
    u32 vct_calltime_1;
    u32 vct_odom_timestamp_2us_1;
    u8 vct_out_fun_in_data_counter_1;
    u8 fun_out_vct_in_data_counter_1;
    struct DAPM_state_data_S dapm_vct_state;
    struct ERRT_zipy_data_S errt_data;
    u32 vct_exec_start_timestamp_2us_1;
    u32 uls_meas_timestamp_2us_1;
    u32 vct_runtime_2;
    u32 vct_calltime_2;
    u32 vct_odom_timestamp_2us_2;
    u8 vct_out_fun_in_data_counter_2;
    u8 fun_out_vct_in_data_counter_2;
    u32 vct_exec_start_timestamp_2us_2;
    u32 uls_meas_timestamp_2us_2;
};

#endif /* I_DAPM_FUN_ZPY_H */
