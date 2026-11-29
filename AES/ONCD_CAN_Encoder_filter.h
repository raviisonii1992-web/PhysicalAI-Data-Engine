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

/** \file ONCD_CAN_Encoder_filter.h
 *
 * ADTF wrapper filter for ONCD Encoder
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

#ifndef _ONCD_CAN_ENCODER_FILTER_HEADER
#define _ONCD_CAN_ENCODER_FILTER_HEADER

/* This is to integrate the filter class into the ADTF environment and give it unique class ID */
#define OID_ADTF_ONCD_ENCODER_FILTER "adtf.valeo.ONCD_Encoder_Filter"

/* adtf includes */
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>
#include <adtf_devicetb.h>
using namespace adtf;


/* include CAN support */
#include "can_support_srv_intf.h"
#include "can_types.h"


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdint.h"
#include "dstring.h"
#include "dstdbool.h"
#include "dassert.h"
#include "dfloat.h"

/******************************************************************************/
/*                            Include other headers                           */
/****************************************************************************/
#include "casp_rat.h"




class cOncdEncoderFilter : public cFilter, public IKernelThreadFunc
{

// Allowes the framework to read out the myFilter description
ADTF_FILTER(OID_ADTF_ONCD_ENCODER_FILTER,
             "ONCD CAN Encoder",
             OBJCAT_Generic
           )

public:
    cOncdEncoderFilter(const tChar* __info);
    virtual ~cOncdEncoderFilter();

    /* cFilter Interfaces */
    tResult Init(tInitStage eStage, IException** );
    tResult Start(IException** );
    tResult Stop(IException** );
    tResult Shutdown(tInitStage eStage, IException** );
    tResult OnPinEvent(IPin* pSource, tInt nEventCode, tInt nParam1, tInt nParam2, IMediaSample* pMediaSample);

private:
    template <typename PinType >tResult RegisterInOutPin(PinType* pIoPin, const tChar* pinName, tUInt32 ui32MajorType, tUInt32 ui32SubType);
    template <typename T> tResult CopyDataToBuffer(IMediaSample* pMediaSample, T* pBuffer);
    
    tResult ThreadFunc(cKernelThread* pThread, tVoid* pvData, tSize szDataSize);
    tResult SendMsgs2CAN(tTimeStamp iTimeStamp);            /* Setting data to CAN msgs and sending */

    tResult SetCANMsgOncomVehInfo1(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp);
    tResult SetCANMsgOncomVehInfo2(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp);
    tResult SetCANMsgOncomVehInfo3(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp);
    tResult SetCANMsgOncomVehInfo4(adtf_devicetb::tCANData* pCANdata, const CASP_oncoming_vehicle_info_S* pOncomVehInfo, tTimeStamp iTimestamp);

    template <typename T> tResult SetSignal(const cString& signalName, T val);

    /* Calculate CRC byte of CAN msg (function by IAV) */
    uint8_t uiCalculateCRC(adtf_devicetb::tCANData* msg, uint8_t uiCRCByte);

    /* Counters of incoming data or thread cycles */
    u8 m_uiCycleCounter;
    u8 m_uiOncomVehInfoCounter;

    cMutex        m_Mutex;          /* mutex for protecting data */
    cKernelThread m_KernelThread;   /* thread */


    /* CAN support */
    cObjectPtr<adtf_devicetb::ICANSupport> m_pCANSupport;
    cObjectPtr<adtf_devicetb::ICANDatabase> m_pDatabase;
    cObjectPtr<adtf_devicetb::ICANMediaCoder> m_pCANCoder;
    /* map CAN messages names to their corresponding IDs */
    typedef std::map<adtf_util::cString, adtf_devicetb::tCANMessageID> tCANname2Id;
    tCANname2Id m_vCANname2id;


    /* Internal buffer */
    CASP_oncoming_vehicle_info_S* m_pOncomVehInfo;

    /* Input Pin */
    cInputPin m_inputPinOncomVehInfo;

    /* Output Pin */
    cOutputPin m_outputPin;

    /* Config */
    u8 m_channel_id;
    u32 m_cycle_time_us;

    /* Timing Spots */
    UCOM_DECLARE_TIMING_SPOT(m_oTSpotUpdateBegin);
    UCOM_DECLARE_TIMING_SPOT(m_oTSpotUpdateEnd);
    UCOM_DECLARE_TIMING_SPOT(m_oTSpotDebugOutBegin);
    UCOM_DECLARE_TIMING_SPOT(m_oTSpotDebugOutEnd);
};

#endif /* _ONCD_CAN_ENCODER_FILTER_HEADER */
