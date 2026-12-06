/*
 * GKChallengeEventHandler.h: the object that receives the challenge events.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKChallenge;

/* The delegate of the challenge event handler. */
@protocol GKChallengeEventHandlerDelegate <NSObject>
@optional
- (BOOL)shouldShowBannerForLocallyReceivedChallenge:(GKChallenge *)challenge;
- (void)localPlayerDidSelectChallenge:(GKChallenge *)challenge;
- (void)localPlayerDidReceiveChallenge:(GKChallenge *)challenge;
- (BOOL)shouldShowBannerForLocallyCompletedChallenge:(GKChallenge *)challenge;
- (void)localPlayerDidCompleteChallenge:(GKChallenge *)challenge;
- (BOOL)shouldShowBannerForRemotelyCompletedChallenge:(GKChallenge *)challenge;
- (void)remotePlayerDidCompleteChallenge:(GKChallenge *)challenge;
@end

/* Sends the challenge events to its delegate. */
NS_CLASS_AVAILABLE_GK(10_8, 6_0)
@interface GKChallengeEventHandler : NSObject

/* Return the challenge event handler of the application. */
+ (GKChallengeEventHandler *)challengeEventHandler;

@property(nonatomic, assign) id <GKChallengeEventHandlerDelegate> delegate;

@end
