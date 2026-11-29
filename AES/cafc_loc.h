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

/** \file cafc_loc.h
 *
 * \ingroup cafc
 * \brief   CAFC configurations.
 *
 */
 
#ifndef I_CAFC_LOC_H
#define I_CAFC_LOC_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
#define RFCI_LOC_MAX_NUM_OBJS    64U

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
typedef u8 idtID;
typedef si16 idtDistanceCm;
typedef si16 idtVelocityCmps;
typedef si16 idtSpeedCmps;
typedef u16 idtLengthCm;
typedef u16 idtWidthCm;
typedef si16 idtOrientationMrad;
typedef u8 idtQuality;
typedef u8 idtReferencePoint;
typedef u16 idtTrackAge;
typedef u8 idtExistenceProbability;
typedef u8 idtObjectType;

typedef u32 idtTimeStamp;
typedef u32 idtCycleNumber;
typedef u8 idtNumObject;

struct idtObjectE
{
    idtID ID;
    idtDistanceCm X;
    idtDistanceCm Y;
    idtVelocityCmps Vx;
    idtVelocityCmps Vy;
    idtVelocityCmps Abs_vx;
    idtVelocityCmps Abs_vy;
    idtSpeedCmps Vabs;
    idtLengthCm Length;
    idtWidthCm Width;
    idtOrientationMrad Orientation;
    idtQuality OrientationQuality;
    idtReferencePoint ReferencePoint;
    idtTrackAge TrackAge;
    idtExistenceProbability ExistenceProbability;
    idtObjectType ObjectType;
};

struct idtObjectHeader
{
    idtTimeStamp TimeStamp;
    idtCycleNumber CycleNumber;
    idtNumObject NumObject;
};

struct idtRadarObject
{
    struct idtObjectHeader header;
    struct idtObjectE item[RFCI_LOC_MAX_NUM_OBJS];
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif  /* I_CAFC_LOC_H */
