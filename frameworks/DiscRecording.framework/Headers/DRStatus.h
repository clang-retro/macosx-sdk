/*
 * DRStatus.h: the keys and values of the status dictionaries of a burn
 * or an erase (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreStatus.h>

extern NSString *const DRErrorStatusAdditionalSenseStringKey;
extern NSString *const DRErrorStatusErrorKey;
extern NSString *const DRErrorStatusErrorStringKey;
extern NSString *const DRErrorStatusKey;
extern NSString *const DRErrorStatusSenseCodeStringKey;
extern NSString *const DRErrorStatusSenseKey;
extern NSString *const DRStatusCurrentSessionKey;
extern NSString *const DRStatusCurrentSpeedKey;
extern NSString *const DRStatusCurrentTrackKey;
extern NSString *const DRStatusEraseTypeKey;
extern NSString *const DRStatusPercentCompleteKey;
extern NSString *const DRStatusStateDone;
extern NSString *const DRStatusStateErasing;
extern NSString *const DRStatusStateFailed;
extern NSString *const DRStatusStateFinishing;
extern NSString *const DRStatusStateKey;
extern NSString *const DRStatusStateNone;
extern NSString *const DRStatusStatePreparing;
extern NSString *const DRStatusStateSessionClose;
extern NSString *const DRStatusStateSessionOpen;
extern NSString *const DRStatusStateTrackClose;
extern NSString *const DRStatusStateTrackOpen;
extern NSString *const DRStatusStateTrackWrite;
extern NSString *const DRStatusStateVerifying;
extern NSString *const DRStatusTotalSessionsKey;
extern NSString *const DRStatusTotalTracksKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRErrorStatusErrorInfoStringKey;
extern NSString *const DRStatusProgressCurrentKPS;
extern NSString *const DRStatusProgressCurrentXFactor;
extern NSString *const DRStatusProgressElapsedTime;
extern NSString *const DRStatusProgressEstimatedTime;
extern NSString *const DRStatusProgressInfoKey;
extern NSString *const DRStatusProgressRemainingTime;
#endif
