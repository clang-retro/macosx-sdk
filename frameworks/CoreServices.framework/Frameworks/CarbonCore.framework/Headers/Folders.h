/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Folders*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FOLDERS__
#define __FOLDERS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CarbonCore/Aliases.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 FNMessage;

enum {
    kFNDirectoryModifiedMessage = 1,
};

typedef struct OpaqueFNSubscriptionRef *FNSubscriptionRef;

enum {
    kFNNoImplicitAllSubscription = 1 << 0,
    kFNNotifyInBackground = 1 << 1,
};

typedef void (*FNSubscriptionProcPtr)(FNMessage message, OptionBits flags, void *refcon, FNSubscriptionRef subscription);
typedef FNSubscriptionProcPtr FNSubscriptionUPP;
extern FNSubscriptionUPP NewFNSubscriptionUPP(FNSubscriptionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void DisposeFNSubscriptionUPP(FNSubscriptionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void InvokeFNSubscriptionUPP(FNMessage message, OptionBits flags, void *refcon, FNSubscriptionRef subscription, FNSubscriptionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FNNotify(const FSRef *ref, FNMessage message, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNNotifyByPath(const UInt8 *path, FNMessage message, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNNotifyAll(FNMessage message, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSubscribe(const FSRef *directoryRef, FNSubscriptionUPP callback, void *refcon, OptionBits flags, FNSubscriptionRef *subscription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSubscribeByPath(const UInt8 *directoryPath, FNSubscriptionUPP callback, void *refcon, OptionBits flags, FNSubscriptionRef *subscription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNUnsubscribe(FNSubscriptionRef subscription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNGetDirectoryForSubscription(FNSubscriptionRef subscription, FSRef *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpDetermineIfSpecIsEnclosedByFolder(short inDomainOrVRefNum, OSType inFolderType, const FSSpec *inSpec, Boolean *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FolderManagerRegisterCallNotificationProcs(OSType signature, void *refCon, UInt32 options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus GetFolderNameUnicode(FSVolumeRefNum vRefNum, OSType foldType, FSVolumeRefNum *foundVRefNum, HFSUniStr255 *name) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FOLDERS__ */
