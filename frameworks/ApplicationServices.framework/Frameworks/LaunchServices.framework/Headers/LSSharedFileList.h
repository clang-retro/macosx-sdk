/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/LSSharedFileList*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LSSHAREDFILELIST__
#define __LSSHAREDFILELIST__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <LaunchServices/IconsCore.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Authorization.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueLSSharedFileListRef *LSSharedFileListRef;

typedef struct OpaqueLSSharedFileListItemRef *LSSharedFileListItemRef;

extern const CFStringRef kLSSharedFileListFavoriteVolumes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListFavoriteItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListRecentApplicationItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListRecentDocumentItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListRecentServerItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListSessionLoginItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListGlobalLoginItems AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListRecentItemsMaxAmount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListVolumesComputerVisible AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListVolumesIDiskVisible AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListVolumesNetworkVisible AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern LSSharedFileListItemRef kLSSharedFileListItemBeforeFirst AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern LSSharedFileListItemRef kLSSharedFileListItemLast AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSSharedFileListItemHidden AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kLSSharedFileListNoUserInteraction = 1,
    kLSSharedFileListDoNotMountVolumes = 2,
};

typedef UInt32 LSSharedFileListResolutionFlags;

typedef void (*LSSharedFileListChangedProcPtr)(LSSharedFileListRef inList, void *context);
typedef LSSharedFileListChangedProcPtr LSSharedFileListChangedUPP;

extern CFTypeID LSSharedFileListGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFTypeID LSSharedFileListItemGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern LSSharedFileListRef LSSharedFileListCreate(CFAllocatorRef inAllocator, CFStringRef inListType, CFTypeRef listOptions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListSetAuthorization(LSSharedFileListRef inList, AuthorizationRef inAuthorization) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void LSSharedFileListAddObserver(LSSharedFileListRef inList, CFRunLoopRef inRunloop, CFStringRef inRunloopMode, LSSharedFileListChangedProcPtr callback, void *context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void LSSharedFileListRemoveObserver(LSSharedFileListRef inList, CFRunLoopRef inRunloop, CFStringRef inRunloopMode, LSSharedFileListChangedProcPtr callback, void *context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern UInt32 LSSharedFileListGetSeedValue(LSSharedFileListRef inList) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFTypeRef LSSharedFileListCopyProperty(LSSharedFileListRef inList, CFStringRef inPropertyName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListSetProperty(LSSharedFileListRef inList, CFStringRef inPropertyName, CFTypeRef inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFArrayRef LSSharedFileListCopySnapshot(LSSharedFileListRef inList, UInt32 *outSnapshotSeed) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern LSSharedFileListItemRef LSSharedFileListInsertItemURL(LSSharedFileListRef inList, LSSharedFileListItemRef insertAfterThisItem, CFStringRef inDisplayName, IconRef inIconRef, CFURLRef inURL, CFDictionaryRef inPropertiesToSet, CFArrayRef inPropertiesToClear) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern LSSharedFileListItemRef LSSharedFileListInsertItemFSRef(LSSharedFileListRef inList, LSSharedFileListItemRef insertAfterThisItem, CFStringRef inDisplayName, IconRef inIconRef, const FSRef *inFSRef, CFDictionaryRef inPropertiesToSet, CFArrayRef inPropertiesToClear) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListItemMove(LSSharedFileListRef inList, LSSharedFileListItemRef inItem, LSSharedFileListItemRef inMoveAfterItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListItemRemove(LSSharedFileListRef inList, LSSharedFileListItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListRemoveAllItems(LSSharedFileListRef inList) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern UInt32 LSSharedFileListItemGetID(LSSharedFileListItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern IconRef LSSharedFileListItemCopyIconRef(LSSharedFileListItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef LSSharedFileListItemCopyDisplayName(LSSharedFileListItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListItemResolve(LSSharedFileListItemRef inItem, UInt32 inFlags, CFURLRef *outURL, FSRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFTypeRef LSSharedFileListItemCopyProperty(LSSharedFileListItemRef inItem, CFStringRef inPropertyName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus LSSharedFileListItemSetProperty(LSSharedFileListItemRef inItem, CFStringRef inPropertyName, CFTypeRef inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern const CFStringRef kLSSharedFileListLoginItemHidden AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LSSHAREDFILELIST__ */
