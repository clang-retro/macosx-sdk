/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Multiprocessing*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MULTIPROCESSING__
#define __MULTIPROCESSING__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 MPTaskStateKind;

enum {
    kMPTaskStateRegisters = 0,
    kMPTaskStateFPU = 1,
    kMPTaskStateVectors = 2,
    kMPTaskStateMachine = 3,
    kMPTaskState32BitMemoryException = 4,
    kMPTaskStateTaskInfo = 5,
};

typedef struct OpaqueMPTaskID *MPTaskID;

extern OSStatus MPExtractTaskState(MPTaskID task, MPTaskStateKind kind, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetTaskState(MPTaskID task, MPTaskStateKind kind, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueMPCoherenceID *MPCoherenceID;

typedef struct OpaqueMPCpuID *MPCpuID;

extern OSStatus MPGetNextCpuID(MPCoherenceID owningCoherenceID, MPCpuID *cpuID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueMPProcessID *MPProcessID;

extern OSStatus MPGetNextTaskID(MPProcessID owningProcessID, MPTaskID *taskID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt8 MPRemoteContext;

typedef void* (*MPRemoteProcedure)(void *parameter);

extern void* MPRemoteCallCFM(MPRemoteProcedure remoteProc, void *parameter, MPRemoteContext context) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueMPOpaqueID *MPOpaqueID;

typedef struct OpaqueMPQueueID *MPQueueID;

typedef struct OpaqueMPSemaphoreID *MPSemaphoreID;

typedef struct OpaqueMPCriticalRegionID *MPCriticalRegionID;

typedef struct OpaqueMPTimerID *MPTimerID;

typedef struct OpaqueMPEventID *MPEventID;

typedef struct OpaqueMPAddressSpaceID *MPAddressSpaceID;

typedef struct OpaqueMPNotificationID *MPNotificationID;

typedef struct OpaqueMPAreaID *MPAreaID;

typedef struct OpaqueMPConsoleID *MPConsoleID;

typedef UInt32 MPOpaqueIDClass;

typedef ItemCount MPSemaphoreCount;

typedef UInt32 MPTaskWeight;

typedef OptionBits MPTaskOptions;

typedef UInt32 MPEventFlags;

typedef UInt32 MPExceptionKind;

typedef UInt32 MPDebuggerLevel;

typedef ItemCount TaskStorageIndex;

typedef LogicalAddress TaskStorageValue;

typedef OSStatus (*TaskProc)(void *parameter);

enum {
    kDurationImmediate = 0,
    kDurationForever = 2147483647,
    kDurationMillisecond = 1,
    kDurationMicrosecond = -1,
};

enum {
    kMPNoID = 0,
    kMPCreateTaskSuspendedMask = 131072,
    kMPCreateTaskTakesAllExceptionsMask = 262144,
    kMPCreateTaskNotDebuggableMask = 524288,
    kMPCreateTaskValidOptionsMask = 917504,
};

enum {
    kMPMaxAllocSize = 1073741824,
    kMPAllocateDefaultAligned = 0,
    kMPAllocate8ByteAligned = 3,
    kMPAllocate16ByteAligned = 4,
    kMPAllocate32ByteAligned = 5,
    kMPAllocate1024ByteAligned = 10,
    kMPAllocate4096ByteAligned = 12,
    kMPAllocateMaxAlignment = 16,
    kMPAllocateAltiVecAligned = 4,
    kMPAllocateVMXAligned = 4,
    kMPAllocateVMPageAligned = 254,
    kMPAllocateInterlockAligned = 255,
};

enum {
    kMPAllocateClearMask = 1,
    kMPAllocateGloballyMask = 2,
    kMPAllocateResidentMask = 4,
    kMPAllocateNoGrowthMask = 16,
    kMPAllocateNoCreateMask = 32,
};

enum {
    kMPPreserveTimerIDMask = 1,
    kMPTimeIsDeltaMask = 2,
    kMPTimeIsDurationMask = 4,
};

enum {
    kMPAnyRemoteContext = 0,
    kMPOwningProcessRemoteContext = 1,
    kMPInterruptRemoteContext = 2,
};

extern UInt32 MPProcessors(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount MPProcessorsScheduled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateTask(TaskProc entryPoint, void *parameter, ByteCount stackSize, MPQueueID notifyQueue, void *terminationParameter1, void *terminationParameter2, MPTaskOptions options, MPTaskID *task) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPTerminateTask(MPTaskID task, OSStatus terminationStatus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetTaskWeight(MPTaskID task, MPTaskWeight weight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean MPTaskIsPreemptive(MPTaskID taskID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPExit(OSStatus status) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPYield(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MPTaskID MPCurrentTaskID(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetTaskType(MPTaskID task, OSType taskType) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus MPAllocateTaskStorageIndex(TaskStorageIndex *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeallocateTaskStorageIndex(TaskStorageIndex index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetTaskStorageValue(TaskStorageIndex index, TaskStorageValue value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TaskStorageValue MPGetTaskStorageValue(TaskStorageIndex index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateQueue(MPQueueID *queue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteQueue(MPQueueID queue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPNotifyQueue(MPQueueID queue, void *param1, void *param2, void *param3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPWaitOnQueue(MPQueueID queue, void **param1, void **param2, void **param3, Duration timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetQueueReserve(MPQueueID queue, ItemCount count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateSemaphore(MPSemaphoreCount maximumValue, MPSemaphoreCount initialValue, MPSemaphoreID *semaphore) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteSemaphore(MPSemaphoreID semaphore) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSignalSemaphore(MPSemaphoreID semaphore) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPWaitOnSemaphore(MPSemaphoreID semaphore, Duration timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateCriticalRegion(MPCriticalRegionID *criticalRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteCriticalRegion(MPCriticalRegionID criticalRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPEnterCriticalRegion(MPCriticalRegionID criticalRegion, Duration timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPExitCriticalRegion(MPCriticalRegionID criticalRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateEvent(MPEventID *event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteEvent(MPEventID event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetEvent(MPEventID event, MPEventFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPWaitForEvent(MPEventID event, MPEventFlags *flags, Duration timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateNotification(MPNotificationID *notificationID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteNotification(MPNotificationID notificationID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPModifyNotification(MPNotificationID notificationID, MPOpaqueID anID, void *notifyParam1, void *notifyParam2, void *notifyParam3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPModifyNotificationParameters(MPNotificationID notificationID, MPOpaqueIDClass kind, void *notifyParam1, void *notifyParam2, void *notifyParam3) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus MPCauseNotification(MPNotificationID notificationID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDelayUntil(AbsoluteTime *expirationTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCreateTimer(MPTimerID *timerID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDeleteTimer(MPTimerID timerID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetTimerNotify(MPTimerID timerID, MPOpaqueID anID, void *notifyParam1, void *notifyParam2, void *notifyParam3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPArmTimer(MPTimerID timerID, AbsoluteTime *expirationTime, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPCancelTimer(MPTimerID timerID, AbsoluteTime *timeRemaining) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern LogicalAddress MPAllocateAligned(ByteCount size, UInt8 alignment, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern LogicalAddress MPAllocate(ByteCount size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPFree(LogicalAddress object) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ByteCount MPGetAllocatedBlockSize(LogicalAddress object) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPBlockCopy(LogicalAddress source, LogicalAddress destination, ByteCount size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPBlockClear(LogicalAddress address, ByteCount size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MPDataToCode(LogicalAddress address, ByteCount size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPSetExceptionHandler(MPTaskID task, MPQueueID exceptionQ) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPDisposeTaskException(MPTaskID task, OptionBits action) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPThrowException(MPTaskID task, MPExceptionKind kind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPRegisterDebugger(MPQueueID queue, MPDebuggerLevel level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MPUnregisterDebugger(MPQueueID queue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void* MPRemoteCall(MPRemoteProcedure remoteProc, void *parameter, MPRemoteContext context) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean _MPIsFullyInitialized(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Duration AbsoluteToDuration(AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MULTIPROCESSING__ */
