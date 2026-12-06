/*
 * CMSync.h: clocks and timebases (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMSYNC_H
#define CMSYNC_H

#include <CoreMedia/CMBase.h>
#include <CoreMedia/CMTime.h>
#include <dispatch/dispatch.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

#ifdef __cplusplus
extern "C" {
#endif

/* A clock: a source of time that runs at a constant rate. */
typedef struct OpaqueCMClock *CMClockRef;
/* A timebase: a timeline that follows a clock or another timebase at a rate. */
typedef struct OpaqueCMTimebase *CMTimebaseRef;
/* A clock or a timebase. */
typedef CFTypeRef CMClockOrTimebaseRef;

/* The errors of the clocks and timebases. */
enum {
	kCMClockError_MissingRequiredParameter = -12745,
	kCMClockError_InvalidParameter = -12746,
	kCMClockError_AllocationFailed = -12747,
	kCMClockError_UnsupportedOperation = -12756
};
enum {
	kCMTimebaseError_MissingRequiredParameter = -12748,
	kCMTimebaseError_InvalidParameter = -12749,
	kCMTimebaseError_AllocationFailed = -12750,
	kCMTimebaseError_TimerIntervalTooShort = -12751,
	kCMTimebaseError_ReadOnly = -12757
};
enum {
	kCMSyncError_MissingRequiredParameter = -12752,
	kCMSyncError_InvalidParameter = -12753,
	kCMSyncError_AllocationFailed = -12754,
	kCMSyncError_RateMustBeNonZero = -12755
};

/* Return the type identifier of a clock. */
CM_EXPORT CFTypeID CMClockGetTypeID(void) CM_AVAILABLE_10_8;
/* Return the clock of the host time (mach_absolute_time). */
CM_EXPORT CMClockRef CMClockGetHostTimeClock(void) CM_AVAILABLE_10_8;
/* Convert a CMTime of the host time clock to host time units, and back. */
CM_EXPORT uint64_t CMClockConvertHostTimeToSystemUnits(CMTime hostTime) CM_AVAILABLE_10_8;
CM_EXPORT CMTime CMClockMakeHostTimeFromSystemUnits(uint64_t hostTime) CM_AVAILABLE_10_8;
/* Return the current time of CLOCK. */
CM_EXPORT CMTime CMClockGetTime(CMClockRef clock) CM_AVAILABLE_10_8;
/* Return the time of CLOCK and the host time at the same instant. */
CM_EXPORT OSStatus CMClockGetAnchorTime(CMClockRef clock, CMTime *outClockTime, CMTime *outReferenceClockTime) CM_AVAILABLE_10_8;
/* Return true when the two clocks can drift from each other. */
CM_EXPORT Boolean CMClockMightDrift(CMClockRef clock, CMClockRef otherClock) CM_AVAILABLE_10_8;
/* Stop the clock; its time does not change after this. */
CM_EXPORT void CMClockInvalidate(CMClockRef clock) CM_AVAILABLE_10_8;

/* Return the type identifier of a timebase. */
CM_EXPORT CFTypeID CMTimebaseGetTypeID(void) CM_AVAILABLE_10_8;
/* Make a timebase that follows MASTERCLOCK or MASTERTIMEBASE. */
CM_EXPORT OSStatus CMTimebaseCreateWithMasterClock(CFAllocatorRef allocator, CMClockRef masterClock, CMTimebaseRef *timebaseOut) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseCreateWithMasterTimebase(CFAllocatorRef allocator, CMTimebaseRef masterTimebase, CMTimebaseRef *timebaseOut) CM_AVAILABLE_10_8;
/* Return the master of TIMEBASE. */
CM_EXPORT CMTimebaseRef CMTimebaseGetMasterTimebase(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
CM_EXPORT CMClockRef CMTimebaseGetMasterClock(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
CM_EXPORT CMClockOrTimebaseRef CMTimebaseGetMaster(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
CM_EXPORT CMClockRef CMTimebaseGetUltimateMasterClock(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
/* Get and set the time of TIMEBASE. */
CM_EXPORT CMTime CMTimebaseGetTime(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
CM_EXPORT CMTime CMTimebaseGetTimeWithTimeScale(CMTimebaseRef timebase, CMTimeScale timescale, CMTimeRoundingMethod method) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetTime(CMTimebaseRef timebase, CMTime time) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetAnchorTime(CMTimebaseRef timebase, CMTime timebaseTime, CMTime immediateMasterTime) CM_AVAILABLE_10_8;
/* Get and set the rate of TIMEBASE. */
CM_EXPORT Float64 CMTimebaseGetRate(CMTimebaseRef timebase) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseGetTimeAndRate(CMTimebaseRef timebase, CMTime *outTime, Float64 *outRate) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetRate(CMTimebaseRef timebase, Float64 rate) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetRateAndAnchorTime(CMTimebaseRef timebase, Float64 rate, CMTime timebaseTime, CMTime immediateMasterTime) CM_AVAILABLE_10_8;
/* Return the rate of TIMEBASE relative to its ultimate master clock. */
CM_EXPORT Float64 CMTimebaseGetEffectiveRate(CMTimebaseRef timebase) CM_AVAILABLE_10_8;

/* Timers that fire at a time of TIMEBASE. */
CM_EXPORT OSStatus CMTimebaseAddTimer(CMTimebaseRef timebase, CFRunLoopTimerRef timer, CFRunLoopRef runloop) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseRemoveTimer(CMTimebaseRef timebase, CFRunLoopTimerRef timer) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetTimerNextFireTime(CMTimebaseRef timebase, CFRunLoopTimerRef timer, CMTime fireTime, uint32_t flags) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetTimerToFireImmediately(CMTimebaseRef timebase, CFRunLoopTimerRef timer) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseAddTimerDispatchSource(CMTimebaseRef timebase, dispatch_source_t timerSource) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseRemoveTimerDispatchSource(CMTimebaseRef timebase, dispatch_source_t timerSource) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetTimerDispatchSourceNextFireTime(CMTimebaseRef timebase, dispatch_source_t timerSource, CMTime fireTime, uint32_t flags) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMTimebaseSetTimerDispatchSourceToFireImmediately(CMTimebaseRef timebase, dispatch_source_t timerSource) CM_AVAILABLE_10_8;

/* Return the relative rate of two clocks or timebases. */
CM_EXPORT Float64 CMSyncGetRelativeRate(CMClockOrTimebaseRef ofClockOrTimebase, CMClockOrTimebaseRef relativeToClockOrTimebase) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMSyncGetRelativeRateAndAnchorTime(CMClockOrTimebaseRef ofClockOrTimebase, CMClockOrTimebaseRef relativeToClockOrTimebase, Float64 *outRelativeRate, CMTime *outOfClockOrTimebaseAnchorTime, CMTime *outRelativeToClockOrTimebaseAnchorTime) CM_AVAILABLE_10_8;
/* Convert TIME from one clock or timebase to another. */
CM_EXPORT CMTime CMSyncConvertTime(CMTime time, CMClockOrTimebaseRef fromClockOrTimebase, CMClockOrTimebaseRef toClockOrTimebase) CM_AVAILABLE_10_8;
/* Return true when the two can drift from each other. */
CM_EXPORT Boolean CMSyncMightDrift(CMClockOrTimebaseRef clockOrTimebase1, CMClockOrTimebaseRef clockOrTimebase2) CM_AVAILABLE_10_8;
/* Return the time of a clock or a timebase. */
CM_EXPORT CMTime CMSyncGetTime(CMClockOrTimebaseRef clockOrTimebase) CM_AVAILABLE_10_8;
/* Wait until the notifications of TIMEBASE are delivered. */
CM_EXPORT OSStatus CMTimebaseNotificationBarrier(CMTimebaseRef timebase) CM_AVAILABLE_10_8;

/* The notifications of a timebase. */
CM_EXPORT const CFStringRef kCMTimebaseNotification_EffectiveRateChanged CM_AVAILABLE_10_8;
CM_EXPORT const CFStringRef kCMTimebaseNotification_TimeJumped CM_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif

#endif
