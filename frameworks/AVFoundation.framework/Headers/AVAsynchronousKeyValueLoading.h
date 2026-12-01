/*
 * AVAsynchronousKeyValueLoading.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

enum {
	AVKeyValueStatusUnknown = 0,
	AVKeyValueStatusLoading = 1,
	AVKeyValueStatusLoaded = 2,
	AVKeyValueStatusFailed = 3,
	AVKeyValueStatusCancelled = 4
};
typedef NSInteger AVKeyValueStatus;

/* The AVAsynchronousKeyValueLoading protocol. */
@protocol AVAsynchronousKeyValueLoading

@required

/* Load values asynchronously for keys completion handler. */
- (void)loadValuesAsynchronouslyForKeys:(NSArray *)keys completionHandler:(void (^)(void))completionHandler;

/* Status of value for key error. */
- (AVKeyValueStatus)statusOfValueForKey:(NSString *)valueForKey error:(NSError **)error;

@end
