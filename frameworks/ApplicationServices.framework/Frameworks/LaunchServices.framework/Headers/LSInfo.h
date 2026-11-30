/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/LSInfo*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LSINFO__
#define __LSINFO__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct LSItemInfoRecord LSItemInfoRecord;

enum {
    kLSAppInTrashErr = -10660,
    kLSUnknownErr = -10810,
    kLSNotAnApplicationErr = -10811,
    kLSNotInitializedErr = -10812,
    kLSDataUnavailableErr = -10813,
    kLSApplicationNotFoundErr = -10814,
    kLSUnknownTypeErr = -10815,
    kLSDataTooOldErr = -10816,
    kLSDataErr = -10817,
    kLSLaunchInProgressErr = -10818,
    kLSNotRegisteredErr = -10819,
    kLSAppDoesNotClaimTypeErr = -10820,
    kLSAppDoesNotSupportSchemeWarning = -10821,
    kLSServerCommunicationErr = -10822,
    kLSCannotSetInfoErr = -10823,
    kLSNoRegistrationInfoErr = -10824,
    kLSIncompatibleSystemVersionErr = -10825,
    kLSNoLaunchPermissionErr = -10826,
    kLSNoExecutableErr = -10827,
    kLSNoClassicEnvironmentErr = -10828,
    kLSMultipleSessionsNotSupportedErr = -10829,
};

typedef OptionBits LSInitializeFlags;

enum {
    kLSInitializeDefaults = 1,
};

enum {
    kLSMinCatInfoBitmap = kFSCatInfoNodeFlags | kFSCatInfoParentDirID | kFSCatInfoFinderInfo | kFSCatInfoFinderXInfo,
};

#define kLSInvalidExtensionIndex 0xFFFFFFFFU

typedef OptionBits LSRequestedInfo;

enum {
    kLSRequestExtension = 1,
    kLSRequestTypeCreator = 2,
    kLSRequestBasicFlagsOnly = 4,
    kLSRequestAppTypeFlags = 8,
    kLSRequestAllFlags = 16,
    kLSRequestIconAndKind = 32,
    kLSRequestExtensionFlagsOnly = 64,
};
#define kLSRequestAllInfo 0xFFFFFFFFU

typedef OptionBits LSItemInfoFlags;

enum {
    kLSItemInfoIsPlainFile = 1,
    kLSItemInfoIsPackage = 2,
    kLSItemInfoIsApplication = 4,
    kLSItemInfoIsContainer = 8,
    kLSItemInfoIsAliasFile = 16,
    kLSItemInfoIsSymlink = 32,
    kLSItemInfoIsInvisible = 64,
    kLSItemInfoIsNativeApp = 128,
    kLSItemInfoIsClassicApp = 256,
    kLSItemInfoAppPrefersNative = 512,
    kLSItemInfoAppPrefersClassic = 1024,
    kLSItemInfoAppIsScriptable = 2048,
    kLSItemInfoIsVolume = 4096,
    kLSItemInfoExtensionIsHidden = 1048576,
};

typedef OptionBits LSAcceptanceFlags;

enum {
    kLSAcceptDefault = 1,
    kLSAcceptAllowLoginUI = 2,
};

typedef OptionBits LSRolesMask;

enum {
    kLSRolesNone = 1,
    kLSRolesViewer = 2,
    kLSRolesEditor = 4,
    kLSRolesShell = 8,
};
#define kLSRolesAll 0xFFFFFFFFU

typedef UInt32 LSKindID;

enum {
    kLSUnknownKindID = 0,
};

enum {
    kLSUnknownType = 0,
    kLSUnknownCreator = 0,
};

struct LSItemInfoRecord {
    LSItemInfoFlags flags;
    OSType filetype;
    OSType creator;
    CFStringRef extension;
#if !__LP64__
    CFStringRef iconFileName;
#endif
#if !__LP64__
    LSKindID kindID;
#endif
};

typedef OptionBits LSHandlerOptions;

enum {
    kLSHandlerOptionsDefault = 0,
    kLSHandlerOptionsIgnoreCreator = 1,
};

extern OSStatus LSInit(LSInitializeFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSTerm(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCopyItemInfoForRef(const FSRef *inItemRef, LSRequestedInfo inWhichInfo, LSItemInfoRecord *outItemInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCopyItemInfoForURL(CFURLRef inURL, LSRequestedInfo inWhichInfo, LSItemInfoRecord *outItemInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSGetExtensionInfo(UniCharCount inNameLen, const UniChar *inNameBuffer, UniCharCount *outExtStartIndex) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus LSCopyDisplayNameForRef(const FSRef *inRef, CFStringRef *outDisplayName) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus LSCopyDisplayNameForURL(CFURLRef inURL, CFStringRef *outDisplayName) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus LSSetExtensionHiddenForRef(const FSRef *inRef, Boolean inHide) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus LSSetExtensionHiddenForURL(CFURLRef inURL, Boolean inHide) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus LSCopyKindStringForRef(const FSRef *inFSRef, CFStringRef *outKindString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCopyKindStringForURL(CFURLRef inURL, CFStringRef *outKindString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCopyKindStringForTypeInfo(OSType inType, OSType inCreator, CFStringRef inExtension, CFStringRef *outKindString) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus LSCopyKindStringForMIMEType(CFStringRef inMIMEType, CFStringRef *outKindString) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus LSGetApplicationForItem(const FSRef *inItemRef, LSRolesMask inRoleMask, FSRef *outAppRef, CFURLRef *outAppURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSGetApplicationForInfo(OSType inType, OSType inCreator, CFStringRef inExtension, LSRolesMask inRoleMask, FSRef *outAppRef, CFURLRef *outAppURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCopyApplicationForMIMEType(CFStringRef inMIMEType, LSRolesMask inRoleMask, CFURLRef *outAppURL) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus LSGetApplicationForURL(CFURLRef inURL, LSRolesMask inRoleMask, FSRef *outAppRef, CFURLRef *outAppURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSFindApplicationForInfo(OSType inCreator, CFStringRef inBundleID, CFStringRef inName, FSRef *outAppRef, CFURLRef *outAppURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCanRefAcceptItem(const FSRef *inItemFSRef, const FSRef *inTargetRef, LSRolesMask inRoleMask, LSAcceptanceFlags inFlags, Boolean *outAcceptsItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSCanURLAcceptURL(CFURLRef inItemURL, CFURLRef inTargetURL, LSRolesMask inRoleMask, LSAcceptanceFlags inFlags, Boolean *outAcceptsItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSRegisterURL(CFURLRef inURL, Boolean inUpdate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus LSRegisterFSRef(const FSRef *inRef, Boolean inUpdate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFArrayRef LSCopyApplicationURLsForURL(CFURLRef inURL, LSRolesMask inRoleMask) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus LSCopyItemAttribute(const FSRef *inItem, LSRolesMask inRoles, CFStringRef inAttributeName, CFTypeRef *outValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSCopyItemAttributes(const FSRef *inItem, LSRolesMask inRoles, CFArrayRef inAttributeNames, CFDictionaryRef *outValues) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef LSCopyDefaultRoleHandlerForContentType(CFStringRef inContentType, LSRolesMask inRole) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFArrayRef LSCopyAllRoleHandlersForContentType(CFStringRef inContentType, LSRolesMask inRole) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSSetDefaultRoleHandlerForContentType(CFStringRef inContentType, LSRolesMask inRole, CFStringRef inHandlerBundleID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern LSHandlerOptions LSGetHandlerOptionsForContentType(CFStringRef inContentType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSSetHandlerOptionsForContentType(CFStringRef inContentType, LSHandlerOptions inOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef LSCopyDefaultHandlerForURLScheme(CFStringRef inURLScheme) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFArrayRef LSCopyAllHandlersForURLScheme(CFStringRef inURLScheme) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSSetDefaultHandlerForURLScheme(CFStringRef inURLScheme, CFStringRef inHandlerBundleID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemContentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemFileType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemFileCreator AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemExtension AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemDisplayName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemDisplayKind AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemRoleHandlerDisplayName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemIsInvisible AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemExtensionIsHidden AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemDisplayNameIfDifferentFromFSName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemDisplayNameLocalizationDictionary AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemDisplayKindLocalizationDictionary AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemCanRunInClassicEnvironment AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemCanRunInNativeEnvironment AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemCanSetExtensionHidden AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemIsExecutable AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemIsScriptable AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemOriginalContentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemPrefersClassicEnvironment AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemPrefersNativeEnvironment AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemProvidesPasteboardServices AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSItemRoleHandlerFSRef AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSDefaultLocalizedValueKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kLSNotificationDatabaseSeedingComplete AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSSetItemAttribute(const FSRef *inItem, LSRolesMask inRoles, CFStringRef inAttributeName, CFTypeRef inValue) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSItemQuarantineProperties AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LSINFO__ */
