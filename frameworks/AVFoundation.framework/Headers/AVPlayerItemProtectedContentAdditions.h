/*
 * AVPlayerItemProtectedContentAdditions.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVPlayerItem.h>

enum {
	AVContentAuthorizationUnknown = 0,
	AVContentAuthorizationCompleted = 1,
	AVContentAuthorizationCancelled = 2,
	AVContentAuthorizationTimedOut = 3,
	AVContentAuthorizationBusy = 4,
	AVContentAuthorizationNotAvailable = 5,
	AVContentAuthorizationNotPossible = 6
};
typedef NSInteger AVContentAuthorizationStatus;

@interface AVPlayerItem (AVPlayerItemProtectedContent)

@property(readonly, nonatomic, getter=isApplicationAuthorizedForPlayback) BOOL applicationAuthorizedForPlayback;
@property(readonly, nonatomic, getter=isAuthorizationRequiredForPlayback) BOOL authorizationRequiredForPlayback;
@property(readonly, nonatomic) AVContentAuthorizationStatus contentAuthorizationRequestStatus;
@property(readonly, nonatomic, getter=isContentAuthorizedForPlayback) BOOL contentAuthorizedForPlayback;

/* Cancel content authorization request. */
- (void)cancelContentAuthorizationRequest;

/* Request content authorization asynchronously with timeout interval completion handler. */
- (void)requestContentAuthorizationAsynchronouslyWithTimeoutInterval:(NSTimeInterval)timeoutInterval completionHandler:(void (^)(void))completionHandler;

@end
