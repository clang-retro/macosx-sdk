/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/AEInteraction*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEINTERACTION__
#define __AEINTERACTION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Events.h>
#include <HIToolbox/Notification.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef Boolean (*AEIdleProcPtr)(EventRecord *theEvent, SInt32 *sleepTime, RgnHandle *mouseRgn);
typedef AEIdleProcPtr AEIdleUPP;
extern AEIdleUPP NewAEIdleUPP(AEIdleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAEIdleUPP(AEIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeAEIdleUPP(EventRecord *theEvent, SInt32 *sleepTime, RgnHandle *mouseRgn, AEIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*AEFilterProcPtr)(EventRecord *theEvent, SInt32 returnID, SInt32 transactionID, const AEAddressDesc *sender);
typedef AEFilterProcPtr AEFilterUPP;
extern AEFilterUPP NewAEFilterUPP(AEFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAEFilterUPP(AEFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeAEFilterUPP(EventRecord *theEvent, SInt32 returnID, SInt32 transactionID, const AEAddressDesc *sender, AEFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt8 AEInteractAllowed;

enum {
    kAEDoNotIgnoreHandler = 0,
    kAEIgnoreAppPhacHandler = 1,
    kAEIgnoreAppEventHandler = 2,
    kAEIgnoreSysPhacHandler = 4,
    kAEIgnoreSysEventHandler = 8,
    kAEIngoreBuiltInEventHandler = 16,
};

#define kAEDontDisposeOnResume ((long)0x80000000)

enum {
    kAENoDispatch = 0,
    kAEUseStandardDispatch = -1,
};

extern OSErr AESend(const AppleEvent *theAppleEvent, AppleEvent *reply, AESendMode sendMode, AESendPriority sendPriority, SInt32 timeOutInTicks, AEIdleUPP idleProc, AEFilterUPP filterProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEProcessAppleEvent(const EventRecord *theEventRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEResetTimer(const AppleEvent *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetInteractionAllowed(AEInteractAllowed *level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESetInteractionAllowed(AEInteractAllowed level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEInteractWithUser(SInt32 timeOutInTicks, NMRecPtr nmReqPtr, AEIdleUPP idleProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESuspendTheCurrentEvent(const AppleEvent *theAppleEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEResumeTheCurrentEvent(const AppleEvent *theAppleEvent, const AppleEvent *reply, AEEventHandlerUPP dispatcher, long handlerRefcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetTheCurrentEvent(AppleEvent *theAppleEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESetTheCurrentEvent(const AppleEvent *theAppleEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEProcessEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEINTERACTION__ */
