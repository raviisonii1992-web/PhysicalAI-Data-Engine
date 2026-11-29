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

/** \file DAPM_VCT_CANFD.C
 *
 * Encoding functions for CANFD
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Karim Dahawy          </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                 </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                  </td></tr>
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

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "dapm_vct_canfd.h"
#include "serl_das_data_ids.h"
#include "serl_das_zpyc.h"

/******************************************************************************/
/*                       Definition of local constants                        */
/******************************************************************************/

#define CAN_MSG_SIZE        64

#define VCT_PAYLOAD_SIZE      ((SERL_DAS_ZPYC_VCTL_DATA_S_SIZE + \
                                SERL_DAS_ZPYC_IEBM_DATA_S_SIZE) * 2)

#define CANFD_VCT_BUFFER_SIZE   VCT_PAYLOAD_SIZE
#define VCT_DEV_ID_BUFFER_SIZE  SERL_DAS_ZPYC_VCT_DEVIDS_S_SIZE

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
#if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
static u8  s_vct_buffer[CANFD_VCT_BUFFER_SIZE];
static u16 s_vct_buffer_pos = 0;
#endif
static u8  s_devid_bundle_id;

/******************************************************************************/
/*                       Prototype of local functions                        */
/******************************************************************************/

/**
 * Rearranges a payload buffer to a can/canfd buffer and adds the header
 *
 * \param[in/out] Payload buffer. Which is also the output can messages buffer.
 * \param[in/out] Pointer to the size. It changes after adding headers bytes.
 * \param[in]     The length of each can message
 * \param[in]     Bundle ID. It gets added to the header. Only 2 bits are used.
 */
static u8 ArrangeBuffer(u8* p_buffer, u16* buffer_size, u8 msg_size, u8 bundle_id);

#if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
static void DAPM_VctCanfdReset(void);
#endif
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * Rearranges a payload buffer to a can/canfd buffer and adds the header
 *
 * \param[in/out] Payload buffer. Which is also the output can messages buffer.
 * \param[in/out] Pointer to the size. It changes after adding headers bytes.
 * \param[in]     The length of each can message
 * \param[in]     Bundle ID. It gets added to the header. Only 2 bits are used.
 */
static u8 ArrangeBuffer(
        u8* p_buffer,
        u16* buffer_size,
        u8 msg_size,
        u8 bundle_id)
{
    u8 num_fragments = 0;
    u8 payload_size = 0;
    u8 i,j;
    u8 mask0,mask1;

    payload_size = msg_size-2U;
    mask0 = (bundle_id & 0x1U) ? 0x80U : 0x00U;
    mask1 = (bundle_id & 0x2U) ? 0x80U : 0x00U;

    if(*buffer_size > 0U)
    {
       num_fragments = (u8)((*buffer_size-1U)/payload_size)+1U;

       for (i = num_fragments ; i > 0U ; i--)
       {
           u16 src_start = (i-1U)*payload_size;
           u16 dst_start = ( ( (i-1U)*msg_size )+2U );
           for (j = payload_size ; j > 0U ; j--)
           {
               p_buffer[((dst_start+j)-1U)] = p_buffer[((src_start+j)-1U)];
           }
           p_buffer[dst_start-2U] = i | mask0;
           p_buffer[dst_start-1U] = num_fragments | mask1;
       }

       *buffer_size = num_fragments*msg_size;
    }
    return num_fragments;
}

#if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
/**
 * @brief
 * Resets the VCT CANFD buffer to be ready for a new cycle
 */
static void DAPM_VctCanfdReset(void)
{
    s_vct_buffer_pos = 0;
}

/******************************************************************************/
/*                       Definition of exported functions                     */
/******************************************************************************/

/**
 * @brief
 * Adds ZPYC iebm debug data
 *
 * @param[in] p_data: Pointer to zpyc iebm debug data
 */
void DAPM_CanfdAddIebmData(const struct ZPYC_iebm_data_S* p_data)
{
    if ((s_vct_buffer_pos+SERL_DAS_ZPYC_IEBM_DATA_S_SIZE) <= CANFD_VCT_BUFFER_SIZE)
    {
        s_vct_buffer_pos += (u16)SERL_DAS_EncodeStruct_ZPYC_iebm_data_S(
                    &s_vct_buffer[s_vct_buffer_pos],
                    CANFD_VCT_BUFFER_SIZE-s_vct_buffer_pos,
                    p_data);
    }
    else
    {
        /* Avoiding buffer overflow */
        _ERRT(FALSE,ERRT_LOW);
    }
}
/**
 * @brief
 * Adds ZPYC vctl debug data
 *
 * @param[in] p_data: Pointer to zpyc vctl debug data
 */
void DAPM_CanfdAddVctlData(const struct ZPYC_vctl_data_S* p_data)
{
    if ((s_vct_buffer_pos+SERL_DAS_ZPYC_VCTL_DATA_S_SIZE) <= CANFD_VCT_BUFFER_SIZE)
    {
        s_vct_buffer_pos += (u16)SERL_DAS_EncodeStruct_ZPYC_vctl_data_S(
                    &s_vct_buffer[s_vct_buffer_pos],
                    CANFD_VCT_BUFFER_SIZE-s_vct_buffer_pos,
                    p_data);
    }
    else
    {
        /* Avoiding buffer overflow */
        _ERRT(FALSE,ERRT_LOW);
    }
}



void DAPM_VctCanfdGetCompressedZpyData(u8** data, u16 *size)
{
    /* return pointer */
    *data = s_vct_buffer;

    /* return size */
    *size = s_vct_buffer_pos;

	/* Resetting the buffer pos after delivering the data. Assuming
	 * that in this context it will be copied and won't be overwritten
	 * from a different context */
	DAPM_VctCanfdReset();
}
#endif

/**
 * @brief
 * Adds ZPYC vct devIds data
 *
 * @param[in] p_data: Pointer to zpyc vct_devIDs data
 */
void DAPM_CanfdSendVctDevIds(const struct ZPYC_vct_devids_S* p_data)
{
    //use CAN_MSG_SIZE instead of FUN_DEV_ID_BUFFER_SIZE as ArrangeBuffer corrupts memory in case buffer
    //size is less than CAN_MSG_SIZE
    u8 s_dev_id_buffer[CAN_MSG_SIZE];
    u16 s_dev_id_pos = 0;

    s_dev_id_pos = (u16)SERL_DAS_EncodeStruct_ZPYC_vct_devids_S(
                    &s_dev_id_buffer[s_dev_id_pos],
                    VCT_DEV_ID_BUFFER_SIZE-s_dev_id_pos,
                    p_data);
    
    s_devid_bundle_id = (s_devid_bundle_id+1U)%4;
    (void)ArrangeBuffer(s_dev_id_buffer,&s_dev_id_pos,CAN_MSG_SIZE,s_devid_bundle_id);


    XDAPM_SendVctDevIDs(s_dev_id_buffer,s_dev_id_pos);
}
