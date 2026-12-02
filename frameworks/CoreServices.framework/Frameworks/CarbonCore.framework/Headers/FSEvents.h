/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/FSEvents*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FSEVENTS__
#define __FSEVENTS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FSEventStreamContext FSEventStreamContext;

typedef UInt32 FSEventStreamCreateFlags;

enum {
    kFSEventStreamCreateFlagNone = 0,
    kFSEventStreamCreateFlagUseCFTypes = 1,
    kFSEventStreamCreateFlagNoDefer = 2,
    kFSEventStreamCreateFlagWatchRoot = 4,
};

typedef UInt32 FSEventStreamEventFlags;

enum {
    kFSEventStreamEventFlagNone = 0,
    kFSEventStreamEventFlagMustScanSubDirs = 1,
    kFSEventStreamEventFlagUserDropped = 2,
    kFSEventStreamEventFlagKernelDropped = 4,
    kFSEventStreamEventFlagEventIdsWrapped = 8,
    kFSEventStreamEventFlagHistoryDone = 16,
    kFSEventStreamEventFlagRootChanged = 32,
    kFSEventStreamEventFlagMount = 64,
    kFSEventStreamEventFlagUnmount = 128,
};

typedef UInt64 FSEventStreamEventId;

#define kFSEventStreamEventIdSinceNow 0xFFFFFFFFFFFFFFFFULL

typedef struct __FSEventStream *FSEventStreamRef;

typedef const struct __FSEventStream *ConstFSEventStreamRef;

#pragma options align=power
struct FSEventStreamContext {
    CFIndex version;
    void *info;
    CFAllocatorRetainCallBack retain;
    CFAllocatorReleaseCallBack release;
    CFAllocatorCopyDescriptionCallBack copyDescription;
};
#pragma options align=reset

typedef void (*FSEventStreamCallback)(ConstFSEventStreamRef streamRef, void *clientCallBackInfo, size_t numEvents, void *eventPaths, const FSEventStreamEventFlags *eventFlags, const FSEventStreamEventId *eventIds);

extern FSEventStreamRef FSEventStreamCreate(CFAllocatorRef allocator, FSEventStreamCallback callback, FSEventStreamContext *context, CFArrayRef pathsToWatch, FSEventStreamEventId sinceWhen, CFTimeInterval latency, FSEventStreamCreateFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern FSEventStreamRef FSEventStreamCreateRelativeToDevice(CFAllocatorRef allocator, FSEventStreamCallback callback, FSEventStreamContext *context, dev_t deviceToWatch, CFArrayRef pathsToWatchRelativeToDevice, FSEventStreamEventId sinceWhen, CFTimeInterval latency, FSEventStreamCreateFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern FSEventStreamEventId FSEventStreamGetLatestEventId(ConstFSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern dev_t FSEventStreamGetDeviceBeingWatched(ConstFSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFArrayRef FSEventStreamCopyPathsBeingWatched(ConstFSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern FSEventStreamEventId FSEventsGetCurrentEventId(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFUUIDRef FSEventsCopyUUIDForDevice(dev_t dev) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern FSEventStreamEventId FSEventsGetLastEventIdForDeviceBeforeTime(dev_t dev, CFAbsoluteTime time) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean FSEventsPurgeEventsForDeviceUpToEventId(dev_t dev, FSEventStreamEventId eventId) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamRetain(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamRelease(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamScheduleWithRunLoop(FSEventStreamRef streamRef, CFRunLoopRef runLoop, CFStringRef runLoopMode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamUnscheduleFromRunLoop(FSEventStreamRef streamRef, CFRunLoopRef runLoop, CFStringRef runLoopMode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamInvalidate(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean FSEventStreamStart(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern FSEventStreamEventId FSEventStreamFlushAsync(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamFlushSync(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamStop(FSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void FSEventStreamShow(ConstFSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef FSEventStreamCopyDescription(ConstFSEventStreamRef streamRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern void FSEventStreamSetDispatchQueue(FSEventStreamRef streamRef, struct dispatch_queue_s *q) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FSEVENTS__ */
