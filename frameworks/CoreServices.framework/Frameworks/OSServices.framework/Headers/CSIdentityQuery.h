/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/CSIdentityQuery*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CSIDENTITYQUERY__
#define __CSIDENTITYQUERY__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <OSServices/CSIdentity.h>
#include <OSServices/CSIdentityAuthority.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CSIdentityQueryClientContext CSIdentityQueryClientContext;

extern CFTypeID CSIdentityQueryGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kCSIdentityQueryGenerateUpdateEvents = 1,
    kCSIdentityQueryIncludeHiddenIdentities = 2,
};

typedef CFOptionFlags CSIdentityQueryFlags;

enum {
    kCSIdentityQueryStringEquals = 1,
    kCSIdentityQueryStringBeginsWith = 2,
};

typedef CFIndex CSIdentityQueryStringComparisonMethod;

extern CSIdentityQueryRef CSIdentityQueryCreate(CFAllocatorRef allocator, CSIdentityClass identityClass, CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityQueryCreateForName(CFAllocatorRef allocator, CFStringRef name, CSIdentityQueryStringComparisonMethod comparisonMethod, CSIdentityClass identityClass, CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityQueryCreateForUUID(CFAllocatorRef allocator, CFUUIDRef uuid, CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityQueryCreateForPosixID(CFAllocatorRef allocator, id_t posixID, CSIdentityClass identityClass, CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityQueryCreateForPersistentReference(CFAllocatorRef allocator, CFDataRef referenceData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityQueryCreateForCurrentUser(CFAllocatorRef allocator) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFArrayRef CSIdentityQueryCopyResults(CSIdentityQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean CSIdentityQueryExecute(CSIdentityQueryRef query, CSIdentityQueryFlags flags, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

enum {
    kCSIdentityQueryEventSearchPhaseFinished = 1,
    kCSIdentityQueryEventResultsAdded = 2,
    kCSIdentityQueryEventResultsChanged = 3,
    kCSIdentityQueryEventResultsRemoved = 4,
    kCSIdentityQueryEventErrorOccurred = 5,
};

typedef CFIndex CSIdentityQueryEvent;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
typedef void (*CSIdentityQueryReceiveEventCallback)(CSIdentityQueryRef query, CSIdentityQueryEvent event, CFArrayRef identities, CFErrorRef error, void *info);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#pragma options align=power
struct CSIdentityQueryClientContext {
    CFIndex version;
    void *info;
    CFAllocatorRetainCallBack retainInfo;
    CFAllocatorReleaseCallBack releaseInfo;
    CFAllocatorCopyDescriptionCallBack copyInfoDescription;
    CSIdentityQueryReceiveEventCallback receiveEvent;
};
#pragma options align=reset
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean CSIdentityQueryExecuteAsynchronously(CSIdentityQueryRef query, CSIdentityQueryFlags flags, const CSIdentityQueryClientContext *clientContext, CFRunLoopRef runLoop, CFStringRef runLoopMode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

extern void CSIdentityQueryStop(CSIdentityQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CSIDENTITYQUERY__ */
