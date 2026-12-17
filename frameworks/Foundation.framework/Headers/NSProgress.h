/*
 * NSProgress.h: an object that reports the progress of a task (10.9
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
@class NSString, NSDictionary, NSNumber, NSURL;

/* A task that reports its progress, with child tasks. */
@interface NSProgress : NSObject
+ (NSProgress *)currentProgress;
+ (NSProgress *)progressWithTotalUnitCount:(int64_t)unitCount;
- (instancetype)initWithParent:(NSProgress *)parentProgressOrNil userInfo:(NSDictionary *)userInfoOrNil;
- (void)becomeCurrentWithPendingUnitCount:(int64_t)unitCount;
- (void)resignCurrent;
@property int64_t totalUnitCount;
@property int64_t completedUnitCount;
@property (copy) NSString *localizedDescription;
@property (copy) NSString *localizedAdditionalDescription;
@property (getter=isCancellable) BOOL cancellable;
@property (getter=isPausable) BOOL pausable;
@property (readonly, getter=isCancelled) BOOL cancelled;
@property (readonly, getter=isPaused) BOOL paused;
@property (copy) void (^cancellationHandler)(void);
@property (copy) void (^pausingHandler)(void);
- (void)setUserInfoObject:(id)objectOrNil forKey:(NSString *)key;
@property (readonly, getter=isIndeterminate) BOOL indeterminate;
@property (readonly) double fractionCompleted;
- (void)cancel;
- (void)pause;
@property (readonly, copy) NSDictionary *userInfo;
@property (copy) NSString *kind;
- (void)publish;
- (void)unpublish;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
+ (NSProgress *)discreteProgressWithTotalUnitCount:(int64_t)unitCount;
- (void)addChild:(NSProgress *)child withPendingUnitCount:(int64_t)inUnitCount;
- (void)resume;
@property (copy) void (^resumingHandler)(void);
#endif
@end

FOUNDATION_EXPORT NSString * const NSProgressEstimatedTimeRemainingKey;
FOUNDATION_EXPORT NSString * const NSProgressThroughputKey;
FOUNDATION_EXPORT NSString * const NSProgressKindFile;
FOUNDATION_EXPORT NSString * const NSProgressFileOperationKindKey;
FOUNDATION_EXPORT NSString * const NSProgressFileOperationKindDownloading;
FOUNDATION_EXPORT NSString * const NSProgressFileOperationKindDecompressingAfterDownloading;
FOUNDATION_EXPORT NSString * const NSProgressFileOperationKindReceiving;
FOUNDATION_EXPORT NSString * const NSProgressFileOperationKindCopying;
FOUNDATION_EXPORT NSString * const NSProgressFileURLKey;
FOUNDATION_EXPORT NSString * const NSProgressFileTotalCountKey;
FOUNDATION_EXPORT NSString * const NSProgressFileCompletedCountKey;
#endif
