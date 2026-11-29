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

/** \file ONCD_CAN_Encoder_filter.cpp
 *
 * ADTF wrapper filter for ONCD CAN Encoder (ONCD_Encoder)
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                 </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                 </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                 </td></tr>
 * <tr> <td> Author:   </td> <td> Philipp Blob         </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT% 13.06.2017    </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> ONCD Encoder </td></tr>
 * <tr> <td> TARGET:    </td> <td> All  </td></tr>
 * </table>
 */

#include "tmp_pdf.h"
#include "ONCD_CAN_Encoder_Filter.h"
#include "pro_xj_hash.h"

#include "can_database_list_intf.h"
#include "can_database_intf.h"
#include "can_types.h"


#define ONCD_ENCODER_DEFAULT_CHANNEL_ID         1           /* Default ID of Channel with PC-CAN */
#define ONCD_ENCODER_DEFAULT_CYCLE_TIME_US      28000       /* Default cycle time of sending msgs to PC-CAN */



/* CAN messages from DBC file tool/adtf/PC_CAN_Long_Lat_CASP.dbc */
#define ONCOM_VEH_INFO_1_MSG_NAME "OncomingVehicleInfo_1"
#define ONCOM_VEH_INFO_2_MSG_NAME "OncomingVehicleInfo_2"
#define ONCOM_VEH_INFO_3_MSG_NAME "OncomingVehicleInfo_3"
#define ONCOM_VEH_INFO_4_MSG_NAME "OncomingVehicleInfo_4"



/* Exprots necessary jump-in points for ADTF in order to make the filter implemented in the Plugin accessible for the framework. */
ADTF_FILTER_PLUGIN("ONCD CAN Encoder",         /* Plugin label.    Display name of the Plugin */
                   OID_ADTF_ONCD_ENCODER_FILTER,           /* Filter class ID. Unique name under which the Filter is addressed inside the configuration. */
                   cOncdEncoderFilter)                    /* Filter class.    The Filter class. */

/**
* Class constructor
*
* \param[in]  __info  This is the name of the filter instance.
*
* \description  The SetProperty in the constructor is necessary if somebody wants to deal with
*               the default values of the properties before init
*/
cOncdEncoderFilter::cOncdEncoderFilter(const tChar* __info) : cFilter(__info)
{
    /** Within the framework, Filters that implement adtf::IConfiguration can transparently resort to any settings
    * (called Properties) from the system configuration. The cBasicFilter already does this.
    * The prerequisite for this is that the Filter defines the Properties which it supports in the constructor
    * and populates these with default values:
    */

    /* setup ADTF filter properties; default values are taken from the algorithm class' default config */
    SetPropertyInt("channel id", ONCD_ENCODER_DEFAULT_CHANNEL_ID);
    SetPropertyInt("cycle time (us)", ONCD_ENCODER_DEFAULT_CYCLE_TIME_US);

    /* Timing Spots */
    UCOM_REGISTER_TIMING_SPOT(cString(OIGetInstanceName()) + "::ONCD_Encoder_Update_Begin", m_oTSpotUpdateBegin);
    UCOM_REGISTER_TIMING_SPOT(cString(OIGetInstanceName()) + "::ONCD_Encoder_Update_End", m_oTSpotUpdateEnd);
    UCOM_REGISTER_TIMING_SPOT(cString(OIGetInstanceName()) + "::ONCD_Encoder_DebugOut_Begin", m_oTSpotDebugOutBegin);
    UCOM_REGISTER_TIMING_SPOT(cString(OIGetInstanceName()) + "::ONCD_Encoder_DebugOut_End", m_oTSpotDebugOutEnd);

    /* Set Counter to zero */
    m_uiOncomVehInfoCounter = 0;
    m_uiCycleCounter = 0;

    /* Initialize buffer */
    m_pOncomVehInfo = new CASP_oncoming_vehicle_info_S();
    memset(m_pOncomVehInfo, 0, sizeof(CASP_oncoming_vehicle_info_S));

}

cOncdEncoderFilter::~cOncdEncoderFilter()
{

}

/**
* Initialization method. It is called on the init phase of the configurations
*
* \param[in]       eStage  Init stage call
* \param[in,out]   __exception_ptr   An Exception pointer where exceptions will be put when failed.
*
* \return          Standard Result Code.
*
* \description     Initialization of the Filter and all members. Important is that the Init() method is called
*                  several times for different init phases—and that during the state transitions it is always
*                  ensured that all other Filters activated in the configuration have already completed the
*                  foregoing phase. Among other things, this is relevant if certain dependencies, such as the
*                  necessity of determining the data format of the connected data source for an associated
*                  Filtergraph arise from the configuration.
*
*/

tResult cOncdEncoderFilter::Init(tInitStage eStage, IException** __exception_ptr = NULL)
{
    /* For the Init function It is necessary to call Init function of the parent class */
    RETURN_IF_FAILED(cFilter::Init(eStage, __exception_ptr));

    /* In StageFirst, Pins are created and registered */
    if (eStage == StageFirst)
    {
        LOG_DUMP("Stage First");

        /* If you create a pin, you have to set the MediaType and the SubType
           After creating the pin, you have to register it */

        ///* Input Pins */
        cObjectPtr<IMediaType> pOncomVehInfoType = new cMediaType(MEDIA_TYPE_STRUCTURED_DATA, CASP_ONCOMING_VEHICLE_INFO_H32);
        RETURN_IF_FAILED(m_inputPinOncomVehInfo.Create("CASP_oncoming_vehicle_info_S", pOncomVehInfoType, static_cast<IPinEventSink*> (this)));
        RETURN_IF_FAILED(RegisterPin(&m_inputPinOncomVehInfo));

        /* Output Pin */
        cObjectPtr<IMediaType> pCANOutputType = new cMediaType(MEDIA_TYPE_CAN, MEDIA_SUBTYPE_CAN_DATA);
        RETURN_IF_FAILED(m_outputPin.Create("CAN", pCANOutputType, static_cast<IPinEventSink*>(this)));
        RETURN_IF_FAILED(RegisterPin(&m_outputPin));
    }


    /* In StageNormal, Properties are read */
    else if (eStage == StageNormal)
    {
        /* push paramters set in ADTF to the algorithm class */

        /* Get ID of Channel with PC-CAN */
        m_channel_id = (u8)GetPropertyInt("channel id", m_channel_id);

        /* Get requsted cycle time of sending msgs to PC-CAN  */
        m_cycle_time_us = (u32)GetPropertyInt("cycle time (us)", m_cycle_time_us);

        /* Create thread */
        RETURN_IF_FAILED(m_KernelThread.Create(cKernelThread::TF_Suspended, static_cast<adtf::IKernelThreadFunc*>(this)));

    }
    /* The StageGraphReady can be used to create new threads, for example... rarely used  */
    else if (eStage == StageGraphReady)
    {
        tResult result;

        /* Get CAN support */
        result = _runtime->GetObject(OID_ADTF_CAN_SUPPORT, IID_ADTF_CAN_SUPPORT, (tVoid**)&m_pCANSupport, __exception_ptr);
        if (!IS_OK(result)) 
        { 
            RETURN_AND_LOG_ERROR_STR(result, "Could not initialize CANSupport.");
        }

        /* Get reference to CAN database */
        result = m_pCANSupport->GetCANDatabase(m_channel_id, &m_pDatabase);
        if (!IS_OK(result)) 
        { 
            RETURN_AND_LOG_ERROR_STR(result, "Could not get the database.");
        }

        /* Retrieve all available CAN messages */
        cObjectPtr<adtf_devicetb::ICANDatabaseList> pListInterface;
        result = m_pDatabase->GetInterface(IID_ADTF_CAN_DATABASE_LIST, (tVoid**)&pListInterface);
        if (!IS_OK(result)) 
        { 
            RETURN_AND_LOG_ERROR_STR(result, "Could not get CAN database for retrieving messages.");
        }

        struct sobj : public adtf_devicetb::ICANDatabaseList::IMessageCallback
        {
            sobj(tCANname2Id* _vCANname2id) : vCANname2id(_vCANname2id)
            {
                vCANname2id->clear();
            }
            tResult HandleMessage(const adtf_devicetb::tMessageInfo* pInfo, __exception)
            {
                (*vCANname2id)[pInfo->strMessageName] = pInfo->nMessageID;
                RETURN_NOERROR;
            }
            tCANname2Id* vCANname2id;
        } ocallback(&m_vCANname2id);
        result = pListInterface->ListCANMessages(&ocallback, __exception_ptr);
        if (!IS_OK(result)) 
        { 
            RETURN_AND_LOG_ERROR_STR(result, "Could not retrieve messages from CAN database.");
        }

        /* get CAN coder */
        result = m_pCANSupport->CreateCoder(&m_pCANCoder);
        if (!IS_OK(result)) 
        { 
            RETURN_AND_LOG_ERROR_STR(result, "Could not create CAN coder."); 
        }

    }

    RETURN_NOERROR;
}

/**
*   The Filter Start Function.
*
* \param[in,out]   __exception_ptr   An Exception pointer where exceptions will be put when failed.
*
* \return          Standard Result Code.
*
* \description      The method Start() activates the Filter function and activates streaming.
*/
tResult cOncdEncoderFilter::Start(IException** __exception_ptr = NULL)
{

    m_uiCycleCounter = 0;

    /* For the Start function It is necessary to call Start function of the parent class  */
    RETURN_IF_FAILED(cFilter::Start(__exception_ptr));

    if (m_KernelThread.GetState() != cKernelThread::TS_Running)
    {
        RETURN_IF_FAILED(m_KernelThread.Run());
    }

    RETURN_NOERROR;
}

/**
*   The Filter Stop Function.
*
* \param[in,out]   __exception_ptr   An Exception pointer where exceptions will be put when failed.
*
* \return          Standard Result Code.
*
* \description     The method Stop() stops the Filter functions.
*/
tResult cOncdEncoderFilter::Stop(IException** __exception_ptr = NULL)
{
    /* For the Stop function It is necessary to call Stop function of the parent class */
    RETURN_IF_FAILED(cFilter::Stop(__exception_ptr));

    if (m_KernelThread.GetState() == cKernelThread::TS_Running)
    {
        RETURN_IF_FAILED(m_KernelThread.Suspend(tTrue));
    }

    RETURN_NOERROR;
}

/**
*   The Filter Shutdown Function.
*
* \param[in,out]   __exception_ptr   An Exception pointer where exceptions will be put when failed.
*
* \return          Standard Result Code.
*
* \description      The method Shutdown() is called before the Filter instance is destroyed upon shutdown
*                   of the system. At this step it is also important — as in the init method — that the init
*                   phases are run through backwards and the shutdown method is thus called several times.
*                   Contains 3 Stages (StageFirst, StageNormal, StageGraphReady)
*                   Can be used to delete objects, terminate threads, etc.
*/
tResult cOncdEncoderFilter::Shutdown(tInitStage eStage, IException** __exception_ptr = NULL)
{
    /* For the Shutdown function It is necessary to call Shutdown function of the parent class */
    RETURN_IF_FAILED(cFilter::Shutdown(eStage, __exception_ptr));

    if (eStage == StageFirst)
    {
    }
    else if (eStage == StageNormal)
    {
        /* Terminate and release thread */
        m_KernelThread.Terminate();
        m_KernelThread.Release();
    }
    else if (eStage == StageGraphReady)
    {
    }

    RETURN_NOERROR;
}

/**
*  The central method for the receiption of a MediaSample.
*
* \param[in]       pSource     The source of the MediaSample
* \param[in]       nEventCode  TODO: Description
* \param[in]       nParam1     TODO: Description
* \param[in]       nParam2     TODO: Description
* \param[in]       pMediaSample  MediaSample

* \return          Standard Result Code.
*
* \description     It is called on every incoming MediaSample and also on any other pin events (e.g.
*                  pin connection, pin registration, …)
*
*/
tResult cOncdEncoderFilter::OnPinEvent(IPin* pSource,
    tInt nEventCode,
    tInt nParam1,
    tInt nParam2,
    IMediaSample* pMediaSample)
{
    tResult result = ERR_NOERROR;

    if (nEventCode == IPinEventSink::PE_MediaSampleReceived)
    {

        ///* Primary input triggers module update */
        if (pSource == &m_inputPinOncomVehInfo)
        {
            /* buffer */
            const CASP_oncoming_vehicle_info_S *oncom_vehicle_info_S;

            /* read inputs from incoming media sample */
            RETURN_IF_FAILED(pMediaSample->Lock((const tVoid **)&oncom_vehicle_info_S));
            /* Lock mutex */
            m_Mutex.Enter();
            /* Increase host state counter, reset counter if it overflows 4 bits */
            m_uiOncomVehInfoCounter = (m_uiOncomVehInfoCounter + 1) % 16;
            /* If we have at least one object */
            if (TRUE == oncom_vehicle_info_S->valid)
            {
                /* Copy data (The ACC target) */
                memcpy(m_pOncomVehInfo, oncom_vehicle_info_S, sizeof(CASP_oncoming_vehicle_info_S));
            }
            /* Unlock */
            m_Mutex.Leave();
            pMediaSample->Unlock(oncom_vehicle_info_S);
        }
        else
        {
            RETURN_ERROR(ERR_NOT_SUPPORTED);
        }

    }

    return result;
}



/**
*  Method of the thread which is periodically triggered (40 ms by default).
*
* \param[in]       pThread     Pointer to thread
* \param[in]       pvData      Pointer to data
* \param[in]       szDataSize  Size of data
* \return          Standard Result Code.
*
* \description     This method is periodically triggered and each time it calls SendMsgs2CAN() method which
*                  is used to send messages to PC-CAN.
*/
tResult cOncdEncoderFilter::ThreadFunc(cKernelThread* pThread, tVoid* pvData, tSize szDataSize)
{
    m_Mutex.Enter();
    tTimeStamp iTimestamp = _clock->GetStreamTime();
    SendMsgs2CAN(iTimestamp);

    /* Increase Cycle counter, reset Cycle counter if it overflows 4 bits */
    m_uiCycleCounter = (m_uiCycleCounter + 1) % 16;

    m_Mutex.Leave();

    cSystem::Sleep(m_cycle_time_us);
    RETURN_NOERROR;
}




/**
* Method for sending messages on PC-CAN to microAutobox.
*
* \param[in]       iTimestamp  Current timestamp
* \return          Standard Result Code.
*
* \description     This method is called periodically from a thread (default period 40 ms). It gradually prepares
*                  and sends CAN messages (see DBC file tool/adtf/CAN_ACC_ADTF_uAutobox.dbc)
*                  to PC-CAN for microAutobox. The messages are send via output pin in order based on their priority
*                  which is given by msg ID (see the DBC file).
*/
tResult cOncdEncoderFilter::SendMsgs2CAN(tTimeStamp iTimeStamp)
{
    cObjectPtr<IMediaSample> pRawCanSample;
    /* buffer for CAN data to be sent */
    adtf_devicetb::tCANData CANdata;

    /* create instance of MediaSample */
    RETURN_IF_FAILED(_runtime->CreateInstance(OID_ADTF_MEDIA_SAMPLE_CAN, IID_ADTF_MEDIA_SAMPLE, (tVoid**)&pRawCanSample));


    /******************/
    /* EGO LANE MODEL */
    /******************/
    /* Prepare and send CAN message OncomingVehicleInfo_1 (0x1B) */
    RETURN_IF_FAILED(SetCANMsgOncomVehInfo1(&CANdata, m_pOncomVehInfo, iTimeStamp));
    RETURN_IF_FAILED(pRawCanSample->Update(iTimeStamp, &CANdata, sizeof(adtf_devicetb::tCANData), 0));
    RETURN_IF_FAILED(m_outputPin.Transmit(pRawCanSample));

    /* Prepare and send CAN message OncomingVehicleInfo_2 (0x1C) */
    RETURN_IF_FAILED(SetCANMsgOncomVehInfo2(&CANdata, m_pOncomVehInfo, iTimeStamp));
    RETURN_IF_FAILED(pRawCanSample->Update(iTimeStamp, &CANdata, sizeof(adtf_devicetb::tCANData), 0));
    RETURN_IF_FAILED(m_outputPin.Transmit(pRawCanSample));

    /* Prepare and send CAN message OncomingVehicleInfo_3 (0x30) */
    RETURN_IF_FAILED(SetCANMsgOncomVehInfo3(&CANdata, m_pOncomVehInfo, iTimeStamp));
    RETURN_IF_FAILED(pRawCanSample->Update(iTimeStamp, &CANdata, sizeof(adtf_devicetb::tCANData), 0));
    RETURN_IF_FAILED(m_outputPin.Transmit(pRawCanSample));

    /* Prepare and send CAN message OncomingVehicleInfo_4 (0x31) */
    RETURN_IF_FAILED(SetCANMsgOncomVehInfo4(&CANdata, m_pOncomVehInfo, iTimeStamp));
    RETURN_IF_FAILED(pRawCanSample->Update(iTimeStamp, &CANdata, sizeof(adtf_devicetb::tCANData), 0));
    RETURN_IF_FAILED(m_outputPin.Transmit(pRawCanSample));

    RETURN_NOERROR;
}



/**
* Prepare and send CAN message OncomingVehicleInfo_1 (0x1B)
*
* \param[in, out]  pCANdata      Pointer to CAN data structure.
* \param[in]       m_pOncomVehInfo
* \param[in]       iTimestamp    Current timestamp
* \return          Standard Result Code.
*
* \description     This method takes CAN message structure and fills its signals with values.
*                  (see DBC file tool/adtf/PC_CAN_Long_Lat_CASP.dbc)
*/
tResult cOncdEncoderFilter::SetCANMsgOncomVehInfo1(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp)
{
    tResult result = 0;

    /* setup message header that data will be provided */
    pCANdata->sHeader.ui8Tag = adtf_devicetb::tCANData::MT_Data;
    /* initialize data field */
    memset(pCANdata->sData.aui8Data, 0, sizeof(pCANdata->sData.aui8Data));
    /* set length of data [bytes] */
    pCANdata->sData.ui8Length = 8;
    /* set timestamp */
    pCANdata->sHeader.tmTimeStamp = iTimestamp;

    /* sets the Coder Data to Set and get value from the given Memory.
    Only after calling Begin it is possible to get values. */
    RETURN_IF_FAILED(m_pCANCoder->Begin((tVoid*)pCANdata, sizeof(adtf_devicetb::tCANData)));

    /* Init a new CAN message */
    adtf_devicetb::tCANMessageID msgId = m_vCANname2id[ONCOM_VEH_INFO_1_MSG_NAME];
    RETURN_IF_FAILED(m_pCANCoder->SetMessageInfo(m_channel_id, msgId, false));

    /* fill in message signals values */
    result += SetSignal(ONCOM_VEH_INFO_1_MSG_NAME".timestamp_us", (tUInt32)pOncomVehInfo->timestamp_us);
    result += SetSignal(ONCOM_VEH_INFO_1_MSG_NAME".oncoming_vehicle_abs_speed_cmps", (tInt32)pOncomVehInfo->oncoming_vehicle_abs_speed_cmps);
    result += SetSignal(ONCOM_VEH_INFO_1_MSG_NAME".update_count", (tUInt32)pOncomVehInfo->update_count);
    result += SetSignal(ONCOM_VEH_INFO_1_MSG_NAME".valid", (tUInt32)pOncomVehInfo->valid);

    return result;
}




/**
* Prepare and send CAN message OncomingVehicleInfo_2 (0x1C)
*
* \param[in, out]  pCANdata      Pointer to CAN data structure.
* \param[in]       m_pOncomVehInfo
* \param[in]       iTimestamp    Current timestamp
* \return          Standard Result Code.
*
* \description     This method takes CAN message structure and fills its signals with values.
*                  (see DBC file tool/adtf/PC_CAN_Long_Lat_CASP.dbc)
*/
tResult cOncdEncoderFilter::SetCANMsgOncomVehInfo2(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp)
{
    tResult result = 0;

    /* setup message header that data will be provided */
    pCANdata->sHeader.ui8Tag = adtf_devicetb::tCANData::MT_Data;
    /* initialize data field */
    memset(pCANdata->sData.aui8Data, 0, sizeof(pCANdata->sData.aui8Data));
    /* set length of data [bytes] */
    pCANdata->sData.ui8Length = 8;
    /* set timestamp */
    pCANdata->sHeader.tmTimeStamp = iTimestamp;

    /* sets the Coder Data to Set and get value from the given Memory.
    Only after calling Begin it is possible to get values. */
    RETURN_IF_FAILED(m_pCANCoder->Begin((tVoid*)pCANdata, sizeof(adtf_devicetb::tCANData)));

    /* Init a new CAN message */
    adtf_devicetb::tCANMessageID msgId = m_vCANname2id[ONCOM_VEH_INFO_2_MSG_NAME];
    RETURN_IF_FAILED(m_pCANCoder->SetMessageInfo(m_channel_id, msgId, false));

    /* fill in message signals values */
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".pedestrian_in_adjacent_lane", (tUInt32)pOncomVehInfo->pedestrian_in_adjacent_lane);
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".oncoming_veh_in_adjacent_lane", (tUInt32)pOncomVehInfo->oncoming_veh_in_adjacent_lane);
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".oncoming_vehicle_will_colide", (tUInt32)pOncomVehInfo->oncoming_vehicle_will_colide);
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".pedestrian_in_ego_lane", (tUInt32)pOncomVehInfo->pedestrian_in_ego_lane);
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".abs_vel_adj_lane_pedest_cmps", (tInt32)pOncomVehInfo->abs_vel_adj_lane_pedest_cmps);
    result += SetSignal(ONCOM_VEH_INFO_2_MSG_NAME".abs_vel_ego_lane_pedest_cmps", (tInt32)pOncomVehInfo->abs_vel_ego_lane_pedest_cmps);

    return result;
}

/**
* Prepare and send CAN message OncomingVehicleInfo_3 (0x30)
*
* \param[in, out]  pCANdata      Pointer to CAN data structure.
* \param[in]       m_pOncomVehInfo
* \param[in]       iTimestamp    Current timestamp
* \return          Standard Result Code.
*
* \description     This method takes CAN message structure and fills its signals with values.
*                  (see DBC file tool/adtf/PC_CAN_Long_Lat_CASP.dbc)
*/
tResult cOncdEncoderFilter::SetCANMsgOncomVehInfo3(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp)
{
    tResult result = 0;

    /* setup message header that data will be provided */
    pCANdata->sHeader.ui8Tag = adtf_devicetb::tCANData::MT_Data;
    /* initialize data field */
    memset(pCANdata->sData.aui8Data, 0, sizeof(pCANdata->sData.aui8Data));
    /* set length of data [bytes] */
    pCANdata->sData.ui8Length = 8;
    /* set timestamp */
    pCANdata->sHeader.tmTimeStamp = iTimestamp;

    /* sets the Coder Data to Set and get value from the given Memory.
    Only after calling Begin it is possible to get values. */
    RETURN_IF_FAILED(m_pCANCoder->Begin((tVoid*)pCANdata, sizeof(adtf_devicetb::tCANData)));

    /* Init a new CAN message */
    adtf_devicetb::tCANMessageID msgId = m_vCANname2id[ONCOM_VEH_INFO_3_MSG_NAME];
    RETURN_IF_FAILED(m_pCANCoder->SetMessageInfo(m_channel_id, msgId, false));

    /* fill in message signals values */
    result += SetSignal(ONCOM_VEH_INFO_3_MSG_NAME".y_pos_adjacent_lane_pedest_cm", (tInt32)pOncomVehInfo->y_pos_adjacent_lane_pedest_cm);
    result += SetSignal(ONCOM_VEH_INFO_3_MSG_NAME".y_pos_ego_lane_pedest_cm", (tInt32)pOncomVehInfo->y_pos_ego_lane_pedest_cm);
    result += SetSignal(ONCOM_VEH_INFO_3_MSG_NAME".y_pos_for_oncoming_vehicle_cm", (tInt32)pOncomVehInfo->y_pos_for_oncoming_vehicle_cm);
    result += SetSignal(ONCOM_VEH_INFO_3_MSG_NAME".oncoming_vehicle_ttc_ms", (tUInt32)pOncomVehInfo->oncoming_vehicle_ttc_ms);

    return result;
}

/**
* Prepare and send CAN message OncomingVehicleInfo_4 (0x31)
*
* \param[in, out]  pCANdata      Pointer to CAN data structure.
* \param[in]       m_pOncomVehInfo
* \param[in]       iTimestamp    Current timestamp
* \return          Standard Result Code.
*
* \description     This method takes CAN message structure and fills its signals with values.
*                  (see DBC file tool/adtf/PC_CAN_Long_Lat_CASP.dbc)
*/
tResult cOncdEncoderFilter::SetCANMsgOncomVehInfo4(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp)
{
    tResult result = 0;

    /* setup message header that data will be provided */
    pCANdata->sHeader.ui8Tag = adtf_devicetb::tCANData::MT_Data;
    /* initialize data field */
    memset(pCANdata->sData.aui8Data, 0, sizeof(pCANdata->sData.aui8Data));
    /* set length of data [bytes] */
    pCANdata->sData.ui8Length = 8;
    /* set timestamp */
    pCANdata->sHeader.tmTimeStamp = iTimestamp;

    /* sets the Coder Data to Set and get value from the given Memory.
    Only after calling Begin it is possible to get values. */
    RETURN_IF_FAILED(m_pCANCoder->Begin((tVoid*)pCANdata, sizeof(adtf_devicetb::tCANData)));

    /* Init a new CAN message */
    adtf_devicetb::tCANMessageID msgId = m_vCANname2id[ONCOM_VEH_INFO_4_MSG_NAME];
    RETURN_IF_FAILED(m_pCANCoder->SetMessageInfo(m_channel_id, msgId, false));

    /* fill in message signals values */
    result += SetSignal(ONCOM_VEH_INFO_4_MSG_NAME".ttc_pedest_in_adjacent_lane_ms", (tUInt32)pOncomVehInfo->ttc_pedest_in_adjacent_lane_ms);
    result += SetSignal(ONCOM_VEH_INFO_4_MSG_NAME".ttc_pedest_in_ego_lane_ms", (tUInt32)pOncomVehInfo->ttc_pedest_in_ego_lane_ms);
    result += SetSignal(ONCOM_VEH_INFO_4_MSG_NAME".adj_pedestrian_speed_status", (tUInt32)pOncomVehInfo->adj_pedestrian_speed_status);

    return result;
}

/**
* Set value of CAN signal
*
* \param[in]  signalName  Name of the CAN signal.
* \param[in]  val         Requested signal value (value to be set).
* \return                 Standard Result Code.
*
* \description     This method sets requested value to the CAN signal which is specified by its name.
*                  (Name of the signal is in the form "CAN_message_name.CAN_signal_name".)
*/
template <typename T>
tResult cOncdEncoderFilter::SetSignal(const cString& signalName, T val)
{
    tUInt8 nTypeTag;
    if (typeid(T) == typeid(tFloat64))     { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_FLOAT64; }
    else if (typeid(T) == typeid(tUInt64)) { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_UINT64; }
    else if (typeid(T) == typeid(tInt64))  { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_INT64; }
    else if (typeid(T) == typeid(tUInt32)) { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_UINT32; }
    else if (typeid(T) == typeid(tInt32))  { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_INT32; }
    else { nTypeTag = adtf_devicetb::tCANSignalValue::TAG_INVALID; }

    if (nTypeTag == adtf_devicetb::tCANSignalValue::TAG_INVALID)
    {
        LOG_WARNING(cString::Format("Signal %s has invalid Tag.", signalName));
    }
    RETURN_IF_FAILED(nTypeTag != adtf_devicetb::tCANSignalValue::TAG_INVALID);

    /* get signal Id providing signal name */
    adtf_devicetb::tCANSignalID signalID;
    RETURN_IF_FAILED(m_pCANCoder->GetSignalID(m_channel_id, signalName, &signalID));

    /* get signal boundaries and clamp signal value in its range */
    const adtf_devicetb::tSignalInfo* pSignalInfo;
    RETURN_IF_FAILED(m_pDatabase->GetSignalInfo(signalID, &pSignalInfo));
    val = (val < T(pSignalInfo->f64Max)) ? val : T(pSignalInfo->f64Max);
    val = (val > T(pSignalInfo->f64Min)) ? val : T(pSignalInfo->f64Min);

    /* update signal in CAN driver */
    adtf_devicetb::tCANSignalValue SignalValue;
    SignalValue.nTypeTag = nTypeTag;
    switch (nTypeTag)
    {
    case adtf_devicetb::tCANSignalValue::TAG_FLOAT64:
        SignalValue.f64Value = val;
        break;
    case adtf_devicetb::tCANSignalValue::TAG_UINT64:
        SignalValue.nui64Value = val;
        break;
    case adtf_devicetb::tCANSignalValue::TAG_INT64:
        SignalValue.ni64Value = val;
        break;
    case adtf_devicetb::tCANSignalValue::TAG_UINT32:
        SignalValue.nui32Value = val;
        break;
    case adtf_devicetb::tCANSignalValue::TAG_INT32:
        SignalValue.ni32Value = val;
        break;
    }
    RETURN_IF_FAILED(m_pCANCoder->SetSignalValue(signalID, &SignalValue));

    RETURN_NOERROR;
}


/**
* Set value of CAN signal
*
* \param[in]  msg        CAN message whose CRC byte is computed.
* \param[in]  uiCRCbyte  Specification what byte of message is CRC byte
* \return                CRC value
*
* \description     This method was copied from IAV's implementation of UCUAdapter for Ares and
*                  adapted for ADTF. It computes CRC byte of CAN message.
*                  (see DBC file tool/adtf/CAN_ACC_ADTF_uAutobox.dbc)
*/
uint8_t cOncdEncoderFilter::uiCalculateCRC(adtf_devicetb::tCANData* msg, uint8_t uiCRCByte)
{
    /* CRC-Result */
    uint8_t uiResult = 0;

    /* iterate through all bytes until DLC reached */
    for (uint8_t uiDataIndex = 0; uiDataIndex < msg->sData.ui8Length; uiDataIndex++)
    {
        /* if byte is not the same as the CRC-Byte - XOR for result */
        if (uiDataIndex != uiCRCByte)
        {
            /* XOR */
            uiResult = (uiResult ^ msg->sData.aui8Data[uiDataIndex]);
        }
    }

    /* return CRC */
    return uiResult;
}





template <typename T> tResult cOncdEncoderFilter::CopyDataToBuffer(IMediaSample* pMediaSample, T* pBuffer)
{
    tResult result = ERR_NOERROR;

    if (pMediaSample->GetSize() == sizeof(T))
    {
        /* save data to buffer */
        T* data_in;
        RETURN_IF_FAILED(pMediaSample->Lock((const tVoid **)&data_in));
        memcpy(pBuffer, data_in, sizeof(T));
        RETURN_IF_FAILED(pMediaSample->Unlock(data_in));
    }
    else
    {
        result = ERR_INVALID_TYPE;
    }

    return result;
}



template <typename PinType >tResult cOncdEncoderFilter::RegisterInOutPin(PinType* pIoPin, const tChar* pinName, tUInt32 ui32MajorType, tUInt32 ui32SubType)
{
    cObjectPtr<IMediaType> pMediaType = new cMediaType(ui32MajorType, ui32SubType);
    RETURN_IF_FAILED(pIoPin->Create(pinName, pMediaType, static_cast<IPinEventSink*> (this)));
    RETURN_IF_FAILED(RegisterPin(pIoPin));

    RETURN_NOERROR;
}
