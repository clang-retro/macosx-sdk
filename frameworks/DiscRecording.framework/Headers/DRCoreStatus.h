/*
 * DRCoreStatus.h: the keys and values of the status dictionaries of a
 * burn or an erase, and of the error status in them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreStatus
#define _H_DRCoreStatus

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const CFStringRef kDRErrorStatusAdditionalSenseStringKey;
extern const CFStringRef kDRErrorStatusErrorKey;
extern const CFStringRef kDRErrorStatusErrorStringKey;
extern const CFStringRef kDRErrorStatusKey;
extern const CFStringRef kDRErrorStatusSenseCodeStringKey;
extern const CFStringRef kDRErrorStatusSenseKey;
extern const CFStringRef kDRStatusCurrentSessionKey;
extern const CFStringRef kDRStatusCurrentSpeedKey;
extern const CFStringRef kDRStatusCurrentTrackKey;
extern const CFStringRef kDRStatusEraseTypeKey;
extern const CFStringRef kDRStatusPercentCompleteKey;
extern const CFStringRef kDRStatusStateDone;
extern const CFStringRef kDRStatusStateErasing;
extern const CFStringRef kDRStatusStateFailed;
extern const CFStringRef kDRStatusStateFinishing;
extern const CFStringRef kDRStatusStateKey;
extern const CFStringRef kDRStatusStateNone;
extern const CFStringRef kDRStatusStatePreparing;
extern const CFStringRef kDRStatusStateSessionClose;
extern const CFStringRef kDRStatusStateSessionOpen;
extern const CFStringRef kDRStatusStateTrackClose;
extern const CFStringRef kDRStatusStateTrackOpen;
extern const CFStringRef kDRStatusStateTrackWrite;
extern const CFStringRef kDRStatusStateVerifying;
extern const CFStringRef kDRStatusTotalSessionsKey;
extern const CFStringRef kDRStatusTotalTracksKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kDRErrorStatusErrorInfoStringKey;
extern const CFStringRef kDRStatusProgressCurrentKPS;
extern const CFStringRef kDRStatusProgressCurrentXFactor;
extern const CFStringRef kDRStatusProgressElapsedTime;
extern const CFStringRef kDRStatusProgressEstimatedTime;
extern const CFStringRef kDRStatusProgressInfoKey;
extern const CFStringRef kDRStatusProgressRemainingTime;
#endif

#ifdef __cplusplus
}
#endif

#endif
