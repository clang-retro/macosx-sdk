/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/SCSI*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __SCSI__
#define __SCSI__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SCSIInstr SCSIInstr;
typedef struct DeviceIdent DeviceIdent;
typedef union CDB CDB;
typedef struct SGRecord SGRecord;
typedef struct SCSIHdr SCSIHdr;
typedef struct SCSIExecIOPB SCSIExecIOPB;
typedef struct SIMInitInfo SIMInitInfo;

#if !__LP64__
struct SCSIInstr {
    SInt16 scOpcode;
    SInt32 scParam1;
    SInt32 scParam2;
};
#endif

enum {
    scInc = 1,
    scNoInc = 2,
    scAdd = 3,
    scMove = 4,
    scLoop = 5,
    scNop = 6,
    scStop = 7,
    scComp = 8,
};

enum {
    scCommErr = 2,
    scArbNBErr = 3,
    scBadParmsErr = 4,
    scPhaseErr = 5,
    scCompareErr = 6,
    scMgrBusyErr = 7,
    scSequenceErr = 8,
    scBusTOErr = 9,
    scComplPhaseErr = 10,
};

enum {
    SCSINop = 0,
    SCSIExecIO = 1,
    SCSIBusInquiry = 3,
    SCSIReleaseQ = 4,
    SCSIAbortCommand = 16,
    SCSIResetBus = 17,
    SCSIResetDevice = 18,
    SCSITerminateIO = 19,
    SCSIGetVirtualIDInfo = 128,
    SCSILoadDriver = 130,
    SCSIOldCall = 132,
    SCSICreateRefNumXref = 133,
    SCSILookupRefNumXref = 134,
    SCSIRemoveRefNumXref = 135,
    SCSIRegisterWithNewXPT = 136,
};

enum {
    scsiDirectionIn = 64,
    scsiDirectionOut = 128,
    scsiDirectionNone = 192,
    scsiDirectionMask = 192,
};

#if !__LP64__
struct DeviceIdent {
    UInt8 diReserved;
    UInt8 bus;
    UInt8 targetID;
    UInt8 LUN;
};
#endif

#if !__LP64__
union CDB {
    UInt8 *cdbPtr;
    UInt8 cdbBytes[16];
};
#endif

typedef CDB *CDBPtr;

#if !__LP64__
struct SGRecord {
    Ptr SGAddr;
    UInt32 SGCount;
};
#endif

typedef void (*SCSICallbackProcPtr)(void *scsiPB);
typedef SCSICallbackProcPtr SCSICallbackUPP;
extern SCSICallbackUPP NewSCSICallbackUPP(SCSICallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSCSICallbackUPP(SCSICallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSCSICallbackUPP(void *scsiPB, SCSICallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct SCSIHdr {
    struct SCSIHdr *qLink;
    SInt16 scsiReserved1;
    UInt16 scsiPBLength;
    UInt8 scsiFunctionCode;
    UInt8 scsiReserved2;
    OSErr scsiResult;
    DeviceIdent scsiDevice;
    SCSICallbackUPP scsiCompletion;
    UInt32 scsiFlags;
    UInt8 *scsiDriverStorage;
    Ptr scsiXPTprivate;
    SInt32 scsiReserved3;
};
#endif

typedef SCSIHdr SCSI_PB;

#if !__LP64__
struct SCSIExecIOPB {
    struct SCSIHdr *qLink;
    SInt16 scsiReserved1;
    UInt16 scsiPBLength;
    UInt8 scsiFunctionCode;
    UInt8 scsiReserved2;
    OSErr scsiResult;
    DeviceIdent scsiDevice;
    SCSICallbackUPP scsiCompletion;
    UInt32 scsiFlags;
    UInt8 *scsiDriverStorage;
    Ptr scsiXPTprivate;
    SInt32 scsiReserved3;
    UInt16 scsiResultFlags;
    UInt16 scsiReserved12;
    UInt8 *scsiDataPtr;
    UInt32 scsiDataLength;
    UInt8 *scsiSensePtr;
    UInt8 scsiSenseLength;
    UInt8 scsiCDBLength;
    UInt16 scsiSGListCount;
    UInt32 scsiReserved4;
    UInt8 scsiSCSIstatus;
    SInt8 scsiSenseResidual;
    UInt16 scsiReserved5;
    SInt32 scsiDataResidual;
    CDB scsiCDB;
    SInt32 scsiTimeout;
    UInt8 *scsiReserved13;
    UInt16 scsiReserved14;
    UInt16 scsiIOFlags;
    UInt8 scsiTagAction;
    UInt8 scsiReserved6;
    UInt16 scsiReserved7;
    UInt16 scsiSelectTimeout;
    UInt8 scsiDataType;
    UInt8 scsiTransferType;
    UInt32 scsiReserved8;
    UInt32 scsiReserved9;
    UInt16 scsiHandshake[8];
    UInt32 scsiReserved10;
    UInt32 scsiReserved11;
    struct SCSIExecIOPB *scsiCommandLink;
    UInt8 scsiSIMpublics[8];
    UInt8 scsiAppleReserved6[8];
    UInt16 scsiCurrentPhase;
    SInt16 scsiSelector;
    OSErr scsiOldCallResult;
    UInt8 scsiSCSImessage;
    UInt8 XPTprivateFlags;
    UInt8 XPTextras[12];
};
#endif

typedef SCSIExecIOPB SCSI_IO;

extern OSErr SCSIAction(SCSI_PB *parameterBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SCSI__ */
