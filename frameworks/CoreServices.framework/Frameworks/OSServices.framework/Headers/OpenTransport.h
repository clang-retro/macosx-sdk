/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/OpenTransport*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __OPENTRANSPORT__
#define __OPENTRANSPORT__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TRegisterRequest TRegisterRequest;
typedef struct TRegisterReply TRegisterReply;
typedef struct TLookupRequest TLookupRequest;
typedef struct TLookupReply TLookupReply;
typedef struct OTPortRecord OTPortRecord;
typedef struct OTBuffer OTBuffer;
typedef struct OTBufferInfo OTBufferInfo;
typedef struct TNetbuf TNetbuf;
typedef struct OTData OTData;
typedef struct OTAddress OTAddress;
typedef struct TBind TBind;
typedef struct TDiscon TDiscon;
typedef struct TCall TCall;
typedef struct TUnitData TUnitData;
typedef struct TUDErr TUDErr;
typedef struct TOptMgmt TOptMgmt;
typedef struct TOptionHeader TOptionHeader;
typedef struct TOption TOption;
typedef struct TEndpointInfo TEndpointInfo;
typedef struct OTLink OTLink;
typedef struct OTLIFO OTLIFO;
typedef struct OTList OTList;

typedef long OTTimerTask;

typedef Boolean (*OTListSearchProcPtr)(const void *ref, OTLink *linkToCheck);
typedef OTListSearchProcPtr OTListSearchUPP;
extern OTListSearchUPP NewOTListSearchUPP(OTListSearchProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOTListSearchUPP(OTListSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeOTListSearchUPP(const void *ref, OTLink *linkToCheck, OTListSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueOTClientContextPtr *OTClientContextPtr;

typedef UInt32 OTInitializationFlags;

extern OSStatus InitOpenTransportInContext(OTInitializationFlags flags, OTClientContextPtr *outClientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CloseOpenTransportInContext(OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt8 *OTClientName;

typedef UInt32 OTEventCode;

typedef SInt32 OTResult;

typedef void (*OTNotifyProcPtr)(void *contextPtr, OTEventCode code, OTResult result, void *cookie);
typedef OTNotifyProcPtr OTNotifyUPP;
extern OTNotifyUPP NewOTNotifyUPP(OTNotifyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOTNotifyUPP(OTNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeOTNotifyUPP(void *contextPtr, OTEventCode code, OTResult result, void *cookie, OTNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRegisterAsClientInContext(OTClientName name, OTNotifyUPP proc, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTUnregisterAsClientInContext(OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueProviderRef *ProviderRef;

typedef ProviderRef EndpointRef;

typedef struct OpaqueOTConfigurationRef *OTConfigurationRef;

typedef UInt32 OTOpenFlags;

extern EndpointRef OTOpenEndpointInContext(OTConfigurationRef config, OTOpenFlags oflag, TEndpointInfo *info, OSStatus *err, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTAsyncOpenEndpointInContext(OTConfigurationRef config, OTOpenFlags oflag, TEndpointInfo *info, OTNotifyUPP upp, void *contextPtr, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ProviderRef MapperRef;

extern MapperRef OTOpenMapperInContext(OTConfigurationRef config, OTOpenFlags oflag, OSStatus *err, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTAsyncOpenMapperInContext(OTConfigurationRef config, OTOpenFlags oflag, OTNotifyUPP upp, void *contextPtr, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 OTStructType;

extern void * OTAllocInContext(EndpointRef ref, OTStructType structType, UInt32 fields, OSStatus *err, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 OTByteCount;

extern void * OTAllocMemInContext(OTByteCount size, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*OTProcessProcPtr)(void *arg);
typedef OTProcessProcPtr OTProcessUPP;
extern OTProcessUPP NewOTProcessUPP(OTProcessProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOTProcessUPP(OTProcessUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeOTProcessUPP(void *arg, OTProcessUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTTimerTask OTCreateTimerTaskInContext(OTProcessUPP upp, void *arg, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 OTTimeout;

extern Boolean OTScheduleTimerTask(OTTimerTask timerTask, OTTimeout milliSeconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCancelTimerTask(OTTimerTask timerTask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTDestroyTimerTask(OTTimerTask timerTask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long OTCreateDeferredTaskInContext(OTProcessUPP upp, void *arg, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 OTFlags;

#if !__LP64__
#pragma options align=power
struct TNetbuf {
    OTByteCount maxlen;
    OTByteCount len;
    UInt8 *buf;
};
#pragma options align=reset
#endif

#if !__LP64__
struct TRegisterRequest {
    TNetbuf name;
    TNetbuf addr;
    OTFlags flags;
};
#endif

typedef SInt32 OTNameID;

#if !__LP64__
struct TRegisterReply {
    TNetbuf addr;
    OTNameID nameid;
};
#endif

#if !__LP64__
struct TLookupRequest {
    TNetbuf name;
    TNetbuf addr;
    UInt32 maxcnt;
    OTTimeout timeout;
    OTFlags flags;
};
#endif

#if !__LP64__
struct TLookupReply {
    TNetbuf names;
    UInt32 rspcount;
};
#endif

extern OSStatus OTRegisterName(MapperRef ref, TRegisterRequest *req, TRegisterReply *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTDeleteName(MapperRef ref, TNetbuf *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTDeleteNameByID(MapperRef ref, OTNameID nameID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTLookupName(MapperRef ref, TLookupRequest *req, TLookupReply *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTEnqueue(void **listHead, void *object, OTByteCount linkOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void * OTDequeue(void **listHead, OTByteCount linkOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink * OTFindLink(OTList *list, OTListSearchUPP proc, const void *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink * OTFindAndRemoveLink(OTList *list, OTListSearchUPP proc, const void *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt8 OTAtomicAdd8(SInt32 toAdd, SInt8 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 OTAtomicAdd16(SInt32 toAdd, SInt16 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCompareAndSwap8(UInt32 oldValue, UInt32 newValue, UInt8 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCompareAndSwap16(UInt32 oldValue, UInt32 newValue, UInt16 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kInitOTForApplicationMask = 1,
    kInitOTForExtensionMask = 2,
};

#define InitOpenTransport() InitOpenTransportInContext(kInitOTForApplicationMask, NULL)

#define CloseOpenTransport() CloseOpenTransportInContext(NULL)

#define OTOpenEndpoint(config, oflag, info, err) OTOpenEndpointInContext(config, oflag, info, err, NULL)

#define OTAsyncOpenEndpoint(config, oflag, info, proc, contextPtr) OTAsyncOpenEndpointInContext(config, oflag, info, proc, contextPtr, NULL)

#define OTOpenMapper(config, oflag, err) OTOpenMapperInContext(config, oflag, err, NULL)

#define OTAsyncOpenMapper(config, oflag, proc, contextPtr) OTAsyncOpenMapperInContext(config, oflag, proc, contextPtr, NULL)

#define OTAlloc(ref, structType, fields, err) OTAllocInContext(ref, structType, fields, err, NULL)

#define OTAllocMem(s) OTAllocMemInContext(s, NULL)

#define OTCreateTimerTask(proc, arg) OTCreateTimerTaskInContext(proc, arg, NULL)

#define OTCreateDeferredTask(proc, arg) OTCreateDeferredTaskInContext(proc, arg, NULL)

typedef UInt8 OTBusType;

typedef UInt16 OTDeviceType;

typedef UInt16 OTSlotNumber;

typedef UInt32 OTPortRef;

extern OTPortRef OTCreatePortRef(OTBusType busType, OTDeviceType devType, OTSlotNumber slot, UInt16 other) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTDeviceType OTGetDeviceTypeFromPortRef(OTPortRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 OTGetBusTypeFromPortRef(OTPortRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTSlotNumber OTGetSlotFromPortRef(OTPortRef ref, UInt16 *other) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTPortRef OTSetDeviceTypeInPortRef(OTPortRef ref, OTDeviceType devType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTPortRef OTSetBusTypeInPortRef(OTPortRef ref, OTBusType busType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 OTItemCount;

#if !__LP64__
struct OTPortRecord {
    OTPortRef fRef;
    UInt32 fPortFlags;
    UInt32 fInfoFlags;
    UInt32 fCapabilities;
    OTItemCount fNumChildPorts;
    OTPortRef *fChildPorts;
    char fPortName[36];
    char fModuleName[32];
    char fSlotID[8];
    char fResourceInfo[32];
    char fReserved[164];
};
#endif

extern Boolean OTGetIndexedPort(OTPortRecord *portRecord, OTItemCount index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTFindPort(OTPortRecord *portRecord, const char *portName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTFindPortByRef(OTPortRecord *portRecord, OTPortRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct OTBuffer {
    void *fLink;
    void *fLink2;
    struct OTBuffer *fNext;
    UInt8 *fData;
    ByteCount fLen;
    void *fSave;
    UInt8 fBand;
    UInt8 fType;
    UInt8 fPad1;
    UInt8 fFlags;
};
#endif

#if !__LP64__
struct OTBufferInfo {
    OTBuffer *fBuffer;
    ByteCount fOffset;
    UInt8 fPad;
};
#endif

extern OTByteCount OTBufferDataSize(OTBuffer *buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTReadBuffer(OTBufferInfo *buffer, void *dest, OTByteCount *len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTReleaseBuffer(OTBuffer *buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTSetFirstClearBit(UInt8 *bitMap, OTByteCount startBit, OTByteCount numBits) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTClearBit(UInt8 *bitMap, OTByteCount bitNo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTSetBit(UInt8 *bitMap, OTByteCount bitNo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTTestBit(UInt8 *bitMap, OTByteCount bitNo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 OTSequence;

typedef SInt32 OTReason;

typedef UInt32 OTQLen;

typedef SInt32 OTCommand;

typedef UInt16 OTUnitDataFlags;

typedef UInt8 OTBand;

typedef SInt32 OTInt32;

typedef UInt32 OTUInt32;

typedef UInt8 OTUInt8Param;

typedef UInt16 OTUInt16Param;

typedef SInt32 OTDataSize;

typedef UInt32 OTServiceType;

typedef UInt32 OTFieldsType;

typedef UInt32 OTXTILevel;

typedef UInt32 OTXTIName;

typedef UInt32 OTXTIStates;

typedef UInt16 OTAddressType;

typedef UnsignedWide OTTimeStamp;

typedef long OTDeferredTaskRef;

typedef long OTSystemTaskRef;

enum {
    kOTInvalidRef = 0,
    kOTInvalidProviderRef = 0,
    kOTInvalidEndpointRef = 0,
    kOTInvalidMapperRef = 0,
};

enum {
    T_LISTEN = 1,
    T_CONNECT = 2,
    T_DATA = 4,
    T_EXDATA = 8,
    T_DISCONNECT = 16,
    T_ERROR = 32,
    T_UDERR = 64,
    T_ORDREL = 128,
    T_GODATA = 256,
    T_GOEXDATA = 512,
    T_REQUEST = 1024,
    T_REPLY = 2048,
    T_PASSCON = 4096,
    T_RESET = 8192,
    kPRIVATEEVENT = 268435456,
    kCOMPLETEEVENT = 536870912,
    T_BINDCOMPLETE = 536870913,
    T_UNBINDCOMPLETE = 536870914,
    T_ACCEPTCOMPLETE = 536870915,
    T_REPLYCOMPLETE = 536870916,
    T_DISCONNECTCOMPLETE = 536870917,
    T_OPTMGMTCOMPLETE = 536870918,
    T_OPENCOMPLETE = 536870919,
    T_GETPROTADDRCOMPLETE = 536870920,
    T_RESOLVEADDRCOMPLETE = 536870921,
    T_GETINFOCOMPLETE = 536870922,
    T_SYNCCOMPLETE = 536870923,
    T_MEMORYRELEASED = 536870924,
    T_REGNAMECOMPLETE = 536870925,
    T_DELNAMECOMPLETE = 536870926,
    T_LKUPNAMECOMPLETE = 536870927,
    T_LKUPNAMERESULT = 536870928,
    kOTSyncIdleEvent = 536870929,
    kSTREAMEVENT = 553648128,
    kOTProviderWillClose = 603979777,
    kOTProviderIsClosed = 603979778,
};

enum {
    T_UNINIT = 0,
    T_UNBND = 1,
    T_IDLE = 2,
    T_OUTCON = 3,
    T_INCON = 4,
    T_DATAXFER = 5,
    T_OUTREL = 6,
    T_INREL = 7,
};

enum {
    T_MORE = 1,
    T_EXPEDITED = 2,
    T_ACKNOWLEDGED = 4,
    T_PARTIALDATA = 8,
    T_NORECEIPT = 16,
    T_TIMEDOUT = 32,
};

enum {
    T_NEGOTIATE = 4,
    T_CHECK = 8,
    T_DEFAULT = 16,
    T_CURRENT = 128,
    T_SUCCESS = 32,
    T_FAILURE = 64,
    T_PARTSUCCESS = 256,
    T_READONLY = 512,
    T_NOTSUPPORT = 1024,
};

enum {
    T_COTS = 1,
    T_COTS_ORD = 2,
    T_CLTS = 3,
    T_TRANS = 5,
    T_TRANS_ORD = 6,
    T_TRANS_CLTS = 7,
};

enum {
    T_SENDZERO = 1,
    T_XPG4_1 = 2,
};

enum {
    T_INFINITE = -1,
    T_INVALID = -2,
};

enum {
    T_BIND = 1,
    T_OPTMGMT = 2,
    T_CALL = 3,
    T_DIS = 4,
    T_UNITDATA = 5,
    T_UDERROR = 6,
    T_INFO = 7,
    T_REPLYDATA = 8,
    T_REQUESTDATA = 9,
    T_UNITREQUEST = 10,
    T_UNITREPLY = 11,
};

enum {
    T_ADDR = 1,
    T_OPT = 2,
    T_UDATA = 4,
    T_ALL = 65535,
};

enum {
    XTI_GENERIC = 65535,
    XTI_DEBUG = 1,
    XTI_LINGER = 128,
    XTI_RCVBUF = 4098,
    XTI_RCVLOWAT = 4100,
    XTI_SNDBUF = 4097,
    XTI_SNDLOWAT = 4099,
    XTI_PROTOTYPE = 4101,
    OPT_CHECKSUM = 1536,
    OPT_RETRYCNT = 1537,
    OPT_INTERVAL = 1538,
    OPT_ENABLEEOM = 1539,
    OPT_SELFSEND = 1540,
    OPT_SERVERSTATUS = 1541,
    OPT_ALERTENABLE = 1542,
    OPT_KEEPALIVE = 8,
    T_YES = 1,
    T_NO = 0,
    T_UNUSED = -1,
    kOTOptionHeaderSize = 16,
    kOTBooleanOptionDataSize = 4,
    kOTBooleanOptionSize = 20,
    kOTOneByteOptionSize = 17,
    kOTTwoByteOptionSize = 18,
    kOTFourByteOptionSize = 20,
};

enum {
    gestaltOpenTptPresentMask = 1,
    gestaltOpenTptLoadedMask = 2,
    gestaltOpenTptAppleTalkPresentMask = 4,
    gestaltOpenTptAppleTalkLoadedMask = 8,
    gestaltOpenTptTCPPresentMask = 16,
    gestaltOpenTptTCPLoadedMask = 32,
    gestaltOpenTptIPXSPXPresentMask = 64,
    gestaltOpenTptIPXSPXLoadedMask = 128,
    gestaltOpenTptVersions = 'otvr',
};

#define kNetbufDataIsOTData (~(UInt32)1)

#define kOTNetbufDataIsOTData kNetbufDataIsOTData

#if !__LP64__
#pragma options align=power
struct OTData {
    void *fNext;
    void *fData;
    OTByteCount fLen;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct OTAddress {
    OTAddressType fAddressType;
    UInt8 fAddress[1];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TBind {
    TNetbuf addr;
    OTQLen qlen;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TDiscon {
    TNetbuf udata;
    OTReason reason;
    OTSequence sequence;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TCall {
    TNetbuf addr;
    TNetbuf opt;
    TNetbuf udata;
    OTSequence sequence;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TUnitData {
    TNetbuf addr;
    TNetbuf opt;
    TNetbuf udata;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TUDErr {
    TNetbuf addr;
    TNetbuf opt;
    SInt32 error;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TOptMgmt {
    TNetbuf opt;
    OTFlags flags;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TOptionHeader {
    OTByteCount len;
    OTXTILevel level;
    OTXTIName name;
    UInt32 status;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TOption {
    OTByteCount len;
    OTXTILevel level;
    OTXTIName name;
    UInt32 status;
    UInt32 value[1];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct TEndpointInfo {
    OTDataSize addr;
    OTDataSize options;
    OTDataSize tsdu;
    OTDataSize etsdu;
    OTDataSize connect;
    OTDataSize discon;
    OTServiceType servtype;
    UInt32 flags;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct OTLink {
    struct OTLink *fNext;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct OTLIFO {
    OTLink *fHead;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct OTList {
    OTLink *fHead;
};
#pragma options align=reset
#endif

extern OSStatus OTCloseProvider(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSetSynchronous(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSetAsynchronous(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTIsSynchronous(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSetBlocking(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSetNonBlocking(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTIsBlocking(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInstallNotifier(ProviderRef ref, OTNotifyUPP proc, void *contextPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTRemoveNotifier(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTUseSyncIdleEvents(ProviderRef ref, Boolean useEvents) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTEnterNotifier(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTLeaveNotifier(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTAckSends(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTDontAckSends(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTIsAckingSends(ProviderRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTCancelSynchronousCalls(ProviderRef ref, OSStatus err) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 OTIoctl(ProviderRef ref, UInt32 cmd, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTGetEndpointInfo(EndpointRef ref, TEndpointInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTGetEndpointState(EndpointRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTLook(EndpointRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTCountDataBytes(EndpointRef ref, OTByteCount *countPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTGetProtAddress(EndpointRef ref, TBind *boundAddr, TBind *peerAddr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTResolveAddress(EndpointRef ref, TBind *reqAddr, TBind *retAddr, OTTimeout timeOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTFree(void *ptr, OTStructType structType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTOptionManagement(EndpointRef ref, TOptMgmt *req, TOptMgmt *ret) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTNextOption(UInt8 *buffer, UInt32 buflen, TOption **prevOptPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TOption* OTFindOption(UInt8 *buffer, UInt32 buflen, OTXTILevel level, OTXTIName name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTBind(EndpointRef ref, TBind *reqAddr, TBind *retAddr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTUnbind(EndpointRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTConnect(EndpointRef ref, TCall *sndCall, TCall *rcvCall) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRcvConnect(EndpointRef ref, TCall *call) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTListen(EndpointRef ref, TCall *call) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTAccept(EndpointRef listener, EndpointRef worker, TCall *call) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSndDisconnect(EndpointRef ref, TCall *call) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSndOrderlyDisconnect(EndpointRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRcvDisconnect(EndpointRef ref, TDiscon *discon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRcvOrderlyDisconnect(EndpointRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTRcv(EndpointRef ref, void *buf, OTByteCount nbytes, OTFlags *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTResult OTSnd(EndpointRef ref, void *buf, OTByteCount nbytes, OTFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTSndUData(EndpointRef ref, TUnitData *udata) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRcvUData(EndpointRef ref, TUnitData *udata, OTFlags *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTRcvUDErr(EndpointRef ref, TUDErr *uderr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTDelay(UInt32 seconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTConfigurationRef OTCreateConfiguration(const char *path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTConfigurationRef OTCloneConfiguration(OTConfigurationRef cfig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTDestroyConfiguration(OTConfigurationRef cfig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTFreeMem(void *mem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTMemcpy(void *dest, const void *src, OTByteCount nBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTMemcmp(const void *mem1, const void *mem2, OTByteCount nBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTMemmove(void *dest, const void *src, OTByteCount nBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTMemzero(void *dest, OTByteCount nBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTMemset(void *dest, OTUInt8Param toSet, OTByteCount nBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTStrLength(const char *str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTStrCopy(char *dest, const char *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTStrCat(char *dest, const char *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTStrEqual(const char *src1, const char *src2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTGetTimeStamp(OTTimeStamp *currentTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTTimeStamp* OTSubtractTimeStamps(OTTimeStamp *result, OTTimeStamp *startTime, OTTimeStamp *endEnd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 OTTimeStampInMilliseconds(OTTimeStamp *delta) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 OTTimeStampInMicroseconds(OTTimeStamp *delta) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 OTElapsedMilliseconds(OTTimeStamp *startTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 OTElapsedMicroseconds(OTTimeStamp *startTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 OTGetClockTimeInSecs(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTLIFOEnqueue(OTLIFO *list, OTLink *link) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTLIFODequeue(OTLIFO *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTLIFOStealList(OTLIFO *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTReverseList(OTLink *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTAddFirst(OTList *list, OTLink *link) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTAddLast(OTList *list, OTLink *link) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTRemoveFirst(OTList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTRemoveLast(OTList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTGetFirst(OTList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTGetLast(OTList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTIsInList(OTList *list, OTLink *link) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTRemoveLink(OTList *list, OTLink *link) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTLink* OTGetIndexedLink(OTList *list, OTItemCount index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTScheduleDeferredTask(long dtCookie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTDestroyDeferredTask(long dtCookie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCanMakeSyncCall(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTAtomicSetBit(UInt8 *bytePtr, OTByteCount bitNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTAtomicClearBit(UInt8 *bytePtr, OTByteCount bitNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTAtomicTestBit(UInt8 *bytePtr, OTByteCount bitNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCompareAndSwapPtr(void *oldValue, void *newValue, void **dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCompareAndSwap32(UInt32 oldValue, UInt32 newValue, UInt32 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 OTAtomicAdd32(SInt32 toAdd, SInt32 *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OPENTRANSPORT__ */
