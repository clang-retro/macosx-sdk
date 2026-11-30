/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/SystemSound*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SYSTEMSOUND__
#define __SYSTEMSOUND__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    kSystemSoundNoError = 0,
    kSystemSoundUnspecifiedError = -1500,
    kSystemSoundClientTimedOutErr = -1501,
};

typedef UInt32 SystemSoundActionID;

typedef OSStatus (*SystemSoundCompletionProcPtr)(SystemSoundActionID actionID, void *userData);
typedef SystemSoundCompletionProcPtr SystemSoundCompletionUPP;
extern SystemSoundCompletionUPP NewSystemSoundCompletionUPP(SystemSoundCompletionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeSystemSoundCompletionUPP(SystemSoundCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus InvokeSystemSoundCompletionUPP(SystemSoundActionID actionID, void *userData, SystemSoundCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void AlertSoundPlay(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void AlertSoundPlayCustomSound(SystemSoundActionID inAction) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void SystemSoundPlay(SystemSoundActionID inAction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SystemSoundGetActionID(const FSRef *userFile, SystemSoundActionID *outAction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SystemSoundRemoveActionID(SystemSoundActionID inAction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SystemSoundSetCompletionRoutine(SystemSoundActionID inAction, CFRunLoopRef inRunLoop, CFStringRef inRunLoopMode, SystemSoundCompletionUPP inCompletionRoutine, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void SystemSoundRemoveCompletionRoutine(SystemSoundActionID inAction) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEMSOUND__ */
