/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Threads*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __THREADS__
#define __THREADS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SchedulerInfoRec SchedulerInfoRec;

typedef UInt16 ThreadState;

enum {
    kReadyThreadState = 0,
    kStoppedThreadState = 1,
    kRunningThreadState = 2,
};

typedef void *ThreadTaskRef;

typedef UInt32 ThreadStyle;

enum {
    kCooperativeThread = 1,
    kPreemptiveThread = 2,
};

typedef unsigned long ThreadID;

enum {
    kNoThreadID = 0,
    kCurrentThreadID = 1,
    kApplicationThreadID = 2,
};

typedef UInt32 ThreadOptions;

enum {
    kNewSuspend = 1,
    kUsePremadeThread = 2,
    kCreateIfNeeded = 4,
    kFPUNotNeeded = 8,
    kExactMatchThread = 16,
};

struct SchedulerInfoRec {
    UInt32 InfoRecSize;
    ThreadID CurrentThreadID;
    ThreadID SuggestedThreadID;
    ThreadID InterruptedCoopThreadID;
};

typedef SchedulerInfoRec *SchedulerInfoRecPtr;

typedef void *voidPtr;

typedef voidPtr (*ThreadEntryProcPtr)(void *threadParam);
typedef ThreadEntryProcPtr ThreadEntryUPP;
extern ThreadEntryUPP NewThreadEntryUPP(ThreadEntryProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThreadEntryUPP(ThreadEntryUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern voidPtr InvokeThreadEntryUPP(void *threadParam, ThreadEntryUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ThreadID (*ThreadSchedulerProcPtr)(SchedulerInfoRecPtr schedulerInfo);
typedef ThreadSchedulerProcPtr ThreadSchedulerUPP;
extern ThreadSchedulerUPP NewThreadSchedulerUPP(ThreadSchedulerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThreadSchedulerUPP(ThreadSchedulerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ThreadID InvokeThreadSchedulerUPP(SchedulerInfoRecPtr schedulerInfo, ThreadSchedulerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ThreadSwitchProcPtr)(ThreadID threadBeingSwitched, void *switchProcParam);
typedef ThreadSwitchProcPtr ThreadSwitchUPP;
extern ThreadSwitchUPP NewThreadSwitchUPP(ThreadSwitchProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThreadSwitchUPP(ThreadSwitchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeThreadSwitchUPP(ThreadID threadBeingSwitched, void *switchProcParam, ThreadSwitchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ThreadTerminationProcPtr)(ThreadID threadTerminated, void *terminationProcParam);
typedef ThreadTerminationProcPtr ThreadTerminationUPP;
extern ThreadTerminationUPP NewThreadTerminationUPP(ThreadTerminationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThreadTerminationUPP(ThreadTerminationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeThreadTerminationUPP(ThreadID threadTerminated, void *terminationProcParam, ThreadTerminationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DebuggerNewThreadProcPtr)(ThreadID threadCreated);
typedef DebuggerNewThreadProcPtr DebuggerNewThreadUPP;
extern DebuggerNewThreadUPP NewDebuggerNewThreadUPP(DebuggerNewThreadProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDebuggerNewThreadUPP(DebuggerNewThreadUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDebuggerNewThreadUPP(ThreadID threadCreated, DebuggerNewThreadUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DebuggerDisposeThreadProcPtr)(ThreadID threadDeleted);
typedef DebuggerDisposeThreadProcPtr DebuggerDisposeThreadUPP;
extern DebuggerDisposeThreadUPP NewDebuggerDisposeThreadUPP(DebuggerDisposeThreadProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDebuggerDisposeThreadUPP(DebuggerDisposeThreadUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDebuggerDisposeThreadUPP(ThreadID threadDeleted, DebuggerDisposeThreadUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ThreadID (*DebuggerThreadSchedulerProcPtr)(SchedulerInfoRecPtr schedulerInfo);
typedef DebuggerThreadSchedulerProcPtr DebuggerThreadSchedulerUPP;
extern DebuggerThreadSchedulerUPP NewDebuggerThreadSchedulerUPP(DebuggerThreadSchedulerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDebuggerThreadSchedulerUPP(DebuggerThreadSchedulerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ThreadID InvokeDebuggerThreadSchedulerUPP(SchedulerInfoRecPtr schedulerInfo, DebuggerThreadSchedulerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ThreadEntryUPP ThreadEntryTPP;

typedef ThreadSchedulerUPP ThreadSchedulerTPP;

typedef ThreadSwitchUPP ThreadSwitchTPP;

typedef ThreadTerminationUPP ThreadTerminationTPP;

typedef DebuggerNewThreadUPP DebuggerNewThreadTPP;

typedef DebuggerDisposeThreadUPP DebuggerDisposeThreadTPP;

typedef DebuggerThreadSchedulerUPP DebuggerThreadSchedulerTPP;

extern OSErr CreateThreadPool(ThreadStyle threadStyle, SInt16 numToCreate, Size stackSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFreeThreadCount(ThreadStyle threadStyle, SInt16 *freeCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSpecificFreeThreadCount(ThreadStyle threadStyle, Size stackSize, SInt16 *freeCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDefaultThreadStackSize(ThreadStyle threadStyle, Size *stackSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ThreadCurrentStackSpace(ThreadID thread, UInt32 *freeStack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewThread(ThreadStyle threadStyle, ThreadEntryTPP threadEntry, void *threadParam, Size stackSize, ThreadOptions options, void **threadResult, ThreadID *threadMade) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadScheduler(ThreadSchedulerTPP threadScheduler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadSwitcher(ThreadID thread, ThreadSwitchTPP threadSwitcher, void *switchProcParam, Boolean inOrOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadTerminator(ThreadID thread, ThreadTerminationTPP threadTerminator, void *terminationProcParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeThread(ThreadID threadToDump, void *threadResult, Boolean recycleThread) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr YieldToAnyThread(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr YieldToThread(ThreadID suggestedThread) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCurrentThread(ThreadID *currentThreadID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetThreadState(ThreadID threadToGet, ThreadState *threadState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadState(ThreadID threadToSet, ThreadState newState, ThreadID suggestedThread) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadStateEndCritical(ThreadID threadToSet, ThreadState newState, ThreadID suggestedThread) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ThreadBeginCritical(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ThreadEndCritical(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDebuggerNotificationProcs(DebuggerNewThreadTPP notifyNewThread, DebuggerDisposeThreadTPP notifyDisposeThread, DebuggerThreadSchedulerTPP notifyThreadScheduler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetThreadCurrentTaskRef(ThreadTaskRef *threadTRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetThreadStateGivenTaskRef(ThreadTaskRef threadTRef, ThreadID threadToGet, ThreadState *threadState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetThreadReadyGivenTaskRef(ThreadTaskRef threadTRef, ThreadID threadToSet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __THREADS__ */
