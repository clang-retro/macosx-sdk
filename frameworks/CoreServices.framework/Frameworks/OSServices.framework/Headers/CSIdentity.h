/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/CSIdentity*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CSIDENTITY__
#define __CSIDENTITY__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <OSServices/CSIdentityAuthority.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/types.h>
#include <Security/SecBase.h>
#include <Security/Authorization.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CSIdentityClientContext CSIdentityClientContext;

typedef struct __CSIdentity *CSIdentityRef;

typedef struct __CSIdentityQuery *CSIdentityQueryRef;

extern const CFStringRef kCSIdentityGeneratePosixName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kCSIdentityClassUser = 1,
    kCSIdentityClassGroup = 2,
};

typedef CFIndex CSIdentityClass;

enum {
    kCSIdentityFlagNone = 0,
    kCSIdentityFlagHidden = 1,
};

typedef CFOptionFlags CSIdentityFlags;

extern CFTypeID CSIdentityGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityRef CSIdentityCreate(CFAllocatorRef allocator, CSIdentityClass identityClass, CFStringRef fullName, CFStringRef posixName, CSIdentityFlags flags, CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityRef CSIdentityCreateCopy(CFAllocatorRef allocator, CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityClass CSIdentityGetClass(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityAuthorityRef CSIdentityGetAuthority(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFUUIDRef CSIdentityGetUUID(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef CSIdentityGetFullName(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern id_t CSIdentityGetPosixID(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef CSIdentityGetPosixName(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef CSIdentityGetEmailAddress(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFURLRef CSIdentityGetImageURL(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFDataRef CSIdentityGetImageData(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef CSIdentityGetImageDataType(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFArrayRef CSIdentityGetAliases(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean CSIdentityIsMemberOfGroup(CSIdentityRef identity, CSIdentityRef group) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean CSIdentityIsHidden(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFDataRef CSIdentityCreatePersistentReference(CFAllocatorRef allocator, CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean CSIdentityIsEnabled(CSIdentityRef user) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean CSIdentityAuthenticateUsingPassword(CSIdentityRef user, CFStringRef password) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern SecCertificateRef CSIdentityGetCertificate(CSIdentityRef user) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityQueryRef CSIdentityCreateGroupMembershipQuery(CFAllocatorRef allocator, CSIdentityRef group) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetFullName(CSIdentityRef identity, CFStringRef fullName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetEmailAddress(CSIdentityRef identity, CFStringRef emailAddress) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetImageURL(CSIdentityRef identity, CFURLRef url) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetImageData(CSIdentityRef identity, CFDataRef imageData, CFStringRef imageDataType) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityAddAlias(CSIdentityRef identity, CFStringRef alias) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityRemoveAlias(CSIdentityRef identity, CFStringRef alias) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityAddMember(CSIdentityRef group, CSIdentityRef member) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityRemoveMember(CSIdentityRef group, CSIdentityRef member) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetIsEnabled(CSIdentityRef user, Boolean isEnabled) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetPassword(CSIdentityRef user, CFStringRef password) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentitySetCertificate(CSIdentityRef user, SecCertificateRef certificate) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityDelete(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean CSIdentityCommit(CSIdentityRef identity, AuthorizationRef authorization, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

enum {
    kCSIdentityCommitCompleted = 1,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
typedef void (*CSIdentityStatusUpdatedCallback)(CSIdentityRef identity, CFIndex status, CFErrorRef error, void *info);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#pragma options align=power
struct CSIdentityClientContext {
    CFIndex version;
    void *info;
    CFAllocatorRetainCallBack retainInfo;
    CFAllocatorReleaseCallBack releaseInfo;
    CFAllocatorCopyDescriptionCallBack copyInfoDescription;
    CSIdentityStatusUpdatedCallback statusUpdated;
};
#pragma options align=reset
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean CSIdentityCommitAsynchronously(CSIdentityRef identity, const CSIdentityClientContext *clientContext, CFRunLoopRef runLoop, CFStringRef runLoopMode, AuthorizationRef authorization) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

extern Boolean CSIdentityIsCommitting(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void CSIdentityRemoveClient(CSIdentityRef identity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CSIDENTITY__ */
