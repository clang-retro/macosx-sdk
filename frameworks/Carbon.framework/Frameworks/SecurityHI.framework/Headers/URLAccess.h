/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/SecurityHI/URLAccess*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __URLACCESS__
#define __URLACCESS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Events.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct URLCallbackInfo URLCallbackInfo;

#define kURLURL "URLString"

#define kURLResourceSize "URLResourceSize"

#define kURLLastModifiedTime "URLLastModifiedTime"

#define kURLMIMEType "URLMIMEType"

#define kURLFileType "URLFileType"

#define kURLFileCreator "URLFileCreator"

#define kURLCharacterSet "URLCharacterSet"

#define kURLResourceName "URLResourceName"

#define kURLHost "URLHost"

#define kURLAuthType "URLAuthType"

#define kURLUserName "URLUserName"

#define kURLPassword "URLPassword"

#define kURLStatusString "URLStatusString"

#define kURLIsSecure "URLIsSecure"

#define kURLCertificate "URLCertificate"

#define kURLTotalItems "URLTotalItems"

#define kURLConnectTimeout "URLConnectTimeout"

#define kURLHTTPRequestMethod "URLHTTPRequestMethod"

#define kURLHTTPRequestHeader "URLHTTPRequestHeader"

#define kURLHTTPRequestBody "URLHTTPRequestBody"

#define kURLHTTPRespHeader "URLHTTPRespHeader"

#define kURLHTTPUserAgent "URLHTTPUserAgent"

#define kURLHTTPRedirectedURL "URLHTTPRedirectedURL"

#define kURLSSLCipherSuite "URLSSLCipherSuite"

typedef struct OpaqueURLReference *URLReference;

typedef UInt32 URLOpenFlags;

typedef UInt32 URLState;

typedef UInt32 URLEvent;

typedef UInt32 URLEventMask;

enum {
    kURLReplaceExistingFlag = 1,
    kURLBinHexFileFlag = 2,
    kURLExpandFileFlag = 4,
    kURLDisplayProgressFlag = 8,
    kURLDisplayAuthFlag = 16,
    kURLUploadFlag = 32,
    kURLIsDirectoryHintFlag = 64,
    kURLDoNotTryAnonymousFlag = 128,
    kURLDirectoryListingFlag = 256,
    kURLExpandAndVerifyFlag = 512,
    kURLNoAutoRedirectFlag = 1024,
    kURLDebinhexOnlyFlag = 2048,
    kURLDoNotDeleteOnErrorFlag = 4096,
    kURLResumeDownloadFlag = 8192,
};

enum {
    kURLNullState = 0,
    kURLInitiatingState = 1,
    kURLLookingUpHostState = 2,
    kURLConnectingState = 3,
    kURLResourceFoundState = 4,
    kURLDownloadingState = 5,
    kURLDataAvailableState = 21,
    kURLTransactionCompleteState = 6,
    kURLErrorOccurredState = 7,
    kURLAbortingState = 8,
    kURLCompletedState = 9,
    kURLUploadingState = 10,
};

enum {
    kURLInitiatedEvent = 1,
    kURLResourceFoundEvent = 4,
    kURLDownloadingEvent = 5,
    kURLAbortInitiatedEvent = 8,
    kURLCompletedEvent = 9,
    kURLErrorOccurredEvent = 7,
    kURLDataAvailableEvent = 21,
    kURLTransactionCompleteEvent = 6,
    kURLUploadingEvent = 10,
    kURLSystemEvent = 29,
    kURLPercentEvent = 30,
    kURLPeriodicEvent = 31,
    kURLPropertyChangedEvent = 32,
};

enum {
    kURLAllBufferEventsMask = 1048576,
};
#define kURLAllNonBufferEventsMask 0xF00003FFU
#define kURLAllEventsMask 0xFFFFFFFFU

struct URLCallbackInfo {
    UInt32 version;
    URLReference urlRef;
    const char *property;
    UInt32 currentSize;
    EventRecord *systemEvent;
};

typedef OSStatus (*URLNotifyProcPtr)(void *userContext, URLEvent event, URLCallbackInfo *callbackInfo);
typedef URLNotifyProcPtr URLNotifyUPP;
extern URLNotifyUPP NewURLNotifyUPP(URLNotifyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeURLNotifyUPP(URLNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeURLNotifyUPP(void *userContext, URLEvent event, URLCallbackInfo *callbackInfo, URLNotifyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*URLSystemEventProcPtr)(void *userContext, EventRecord *event);
typedef URLSystemEventProcPtr URLSystemEventUPP;
extern URLSystemEventUPP NewURLSystemEventUPP(URLSystemEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeURLSystemEventUPP(URLSystemEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeURLSystemEventUPP(void *userContext, EventRecord *event, URLSystemEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetURLAccessVersion(UInt32 *returnVers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLSimpleDownload(const char *url, FSSpec *destination, Handle destinationHandle, URLOpenFlags openFlags, URLSystemEventUPP eventProc, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLDownload(URLReference urlRef, FSSpec *destination, Handle destinationHandle, URLOpenFlags openFlags, URLSystemEventUPP eventProc, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLSimpleUpload(const char *url, const FSSpec *source, URLOpenFlags openFlags, URLSystemEventUPP eventProc, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLUpload(URLReference urlRef, const FSSpec *source, URLOpenFlags openFlags, URLSystemEventUPP eventProc, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLNewReference(const char *url, URLReference *urlRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLDisposeReference(URLReference urlRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLOpen(URLReference urlRef, FSSpec *fileSpec, URLOpenFlags openFlags, URLNotifyUPP notifyProc, URLEventMask eventRegister, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLAbort(URLReference urlRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetDataAvailable(URLReference urlRef, Size *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetBuffer(URLReference urlRef, void **buffer, Size *bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLReleaseBuffer(URLReference urlRef, void *buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetProperty(URLReference urlRef, const char *property, void *propertyBuffer, Size bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetPropertySize(URLReference urlRef, const char *property, Size *propertySize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLSetProperty(URLReference urlRef, const char *property, void *propertyBuffer, Size bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetCurrentState(URLReference urlRef, URLState *state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetError(URLReference urlRef, OSStatus *urlError) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus URLGetFileInfo(StringPtr fName, OSType *fType, OSType *fCreator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __URLACCESS__ */
