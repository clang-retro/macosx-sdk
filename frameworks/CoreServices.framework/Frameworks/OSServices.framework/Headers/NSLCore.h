/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/NSLCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __NSLCORE__
#define __NSLCORE__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CarbonCore/Threads.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct NSLError NSLError;
typedef struct NSLClientAsyncInfo NSLClientAsyncInfo;
typedef struct NSLPluginAsyncInfo NSLPluginAsyncInfo;
typedef struct NSLTypedData NSLTypedData;
typedef struct NSLServicesListHeader NSLServicesListHeader;

typedef UInt32 NSLSearchState;

enum {
    kNSLSearchStateBufferFull = 1,
    kNSLSearchStateOnGoing = 2,
    kNSLSearchStateComplete = 3,
    kNSLSearchStateStalled = 4,
    kNSLWaitingForContinue = 5,
};

typedef UInt32 NSLEventCode;

enum {
    kNSLServicesLookupDataEvent = 6,
    kNSLNeighborhoodLookupDataEvent = 7,
    kNSLNewDataEvent = 8,
    kNSLContinueLookupEvent = 9,
};

typedef UInt32 NSLClientRef;

typedef UInt32 NSLRequestRef;

typedef UInt32 NSLOneBasedIndex;

typedef char *NSLPath;

typedef char *NSLServiceType;

typedef Handle NSLServicesList;

typedef unsigned char *NSLNeighborhood;

#pragma options align=power
struct NSLError {
    OSStatus theErr;
    UInt32 theContext;
};
#pragma options align=reset

typedef NSLError *NSLErrorPtr;

enum {
    kNSLMinSystemVersion = 2304,
    kNSLMinOTVersion = 304,
    kNSLDefaultListSize = 256,
    kNSLURLDelimiter = ',',
    kNSLNoContext = 0,
};

#pragma options align=power
struct NSLClientAsyncInfo {
    void *clientContextPtr;
    void *mgrContextPtr;
    char *resultBuffer;
    long bufferLen;
    long maxBufferSize;
    UInt32 startTime;
    UInt32 intStartTime;
    UInt32 maxSearchTime;
    UInt32 alertInterval;
    UInt32 totalItems;
    UInt32 alertThreshold;
    NSLSearchState searchState;
    NSLError searchResult;
    NSLEventCode searchDataType;
};
#pragma options align=reset

typedef NSLClientAsyncInfo *NSLClientAsyncInfoPtr;

#pragma options align=power
struct NSLPluginAsyncInfo {
    void *mgrContextPtr;
    void *pluginContextPtr;
    void *pluginPtr;
    char *resultBuffer;
    long bufferLen;
    long maxBufferSize;
    UInt32 maxSearchTime;
    UInt32 reserved1;
    UInt32 reserved2;
    UInt32 reserved3;
    NSLClientRef clientRef;
    NSLRequestRef requestRef;
    NSLSearchState searchState;
    OSStatus searchResult;
};
#pragma options align=reset

typedef NSLPluginAsyncInfo *NSLPluginAsyncInfoPtr;

typedef void (*NSLMgrNotifyProcPtr)(NSLPluginAsyncInfo *thePluginAsyncInfo);
typedef NSLMgrNotifyProcPtr NSLMgrNotifyUPP;
extern NSLMgrNotifyUPP NewNSLMgrNotifyUPP(NSLMgrNotifyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNSLMgrNotifyUPP(NSLMgrNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNSLMgrNotifyUPP(NSLPluginAsyncInfo *thePluginAsyncInfo, NSLMgrNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*NSLClientNotifyProcPtr)(NSLClientAsyncInfo *theClientAsyncInfo);
typedef NSLClientNotifyProcPtr NSLClientNotifyUPP;
extern NSLClientNotifyUPP NewNSLClientNotifyUPP(NSLClientNotifyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNSLClientNotifyUPP(NSLClientNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNSLClientNotifyUPP(NSLClientAsyncInfo *theClientAsyncInfo, NSLClientNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=power
struct NSLTypedData {
    unsigned long dataType;
    unsigned long lengthOfData;
};
#pragma options align=reset

typedef NSLTypedData *NSLTypedDataPtr;

#pragma options align=power
struct NSLServicesListHeader {
    unsigned long numServices;
    unsigned long logicalLen;
};
#pragma options align=reset

typedef NSLServicesListHeader *NSLServicesListHeaderPtr;

extern UInt32 NSLLibraryVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLStandardRegisterURL(NSLPath urlToRegister, NSLNeighborhood neighborhoodToRegisterIn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLStandardDeregisterURL(NSLPath urlToDeregister, NSLNeighborhood neighborhoodToDeregisterIn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLHexEncodeText(const char *rawText, UInt16 rawTextLen, char *newTextBuffer, UInt16 *newTextBufferLen, Boolean *textChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLHexDecodeText(const char *encodedText, UInt16 encodedTextLen, char *decodedTextBuffer, UInt16 *decodedTextBufferLen, Boolean *textChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLServicesList NSLMakeNewServicesList(const char *initialServiceList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLAddServiceToServicesList(NSLServicesList serviceList, NSLServiceType serviceType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NSLDisposeServicesList(NSLServicesList theList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLNeighborhood NSLMakeNewNeighborhood(const char *name, const char *protocolList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLCopyNeighborhood(NSLNeighborhood neighborhood, NSLNeighborhood *copy) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLNeighborhood NSLFreeNeighborhood(NSLNeighborhood neighborhood) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NSLGetNameFromNeighborhood(NSLNeighborhood neighborhood, char **name, long *length) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long NSLGetNeighborhoodLength(NSLNeighborhood neighborhood) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLMakeServicesRequestPB(NSLServicesList serviceList, NSLTypedDataPtr *newDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLTypedDataPtr NSLFreeTypedDataPtr(NSLTypedDataPtr nslTypeData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean NSLGetNextUrl(NSLClientAsyncInfoPtr infoPtr, char **urlPtr, long *urlLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean NSLGetNextNeighborhood(NSLClientAsyncInfoPtr infoPtr, NSLNeighborhood *neighborhood, long *neighborhoodLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLErrorToString(NSLError theErr, char *errorString, char *solutionString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLOpenNavigationAPI(NSLClientRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NSLCloseNavigationAPI(NSLClientRef theClient) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLPrepareRequest(NSLClientNotifyUPP notifier, void *contextPtr, NSLClientRef theClient, NSLRequestRef *ref, char *bufPtr, unsigned long bufLen, NSLClientAsyncInfoPtr *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLStartNeighborhoodLookup(NSLRequestRef ref, NSLNeighborhood neighborhood, NSLClientAsyncInfo *asyncInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLStartServicesLookup(NSLRequestRef ref, NSLNeighborhood neighborhood, NSLTypedDataPtr requestData, NSLClientAsyncInfo *asyncInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLContinueLookup(NSLClientAsyncInfo *asyncInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLCancelRequest(NSLRequestRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NSLError NSLDeleteRequest(NSLRequestRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLParseServicesRequestPB(NSLTypedDataPtr newDataPtr, char **serviceListPtr, UInt16 *serviceListLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLParseServiceRegistrationPB(NSLTypedDataPtr newDataPtr, NSLNeighborhood *neighborhoodPtr, UInt16 *neighborhoodLen, char **urlPtr, UInt16 *urlLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLGetErrorStringsFromResource(OSStatus theErr, const FSSpec *fileSpecPtr, SInt16 errorResID, char *errorString, char *solutionString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean NSLServiceIsInServiceList(NSLServicesList serviceList, NSLServiceType svcToFind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLGetServiceFromURL(char *theURL, char **svcString, UInt16 *svcLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NSLNewThread(ThreadStyle threadStyle, ThreadEntryProcPtr threadEntry, void *threadParam, Size stackSize, ThreadOptions options, void **threadResult, ThreadID *threadMade) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NSLDisposeThread(ThreadID threadToDump, void *threadResult, Boolean recycleThread) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __NSLCORE__ */
