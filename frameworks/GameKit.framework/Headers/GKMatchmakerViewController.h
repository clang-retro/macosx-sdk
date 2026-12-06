/*
 * GKMatchmakerViewController.h: the view controller that finds players for a match.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>
#import <GameKit/GKMatchmaker.h>

@class GKMatch;
@protocol GKMatchmakerViewControllerDelegate;

/* Finds players for a real-time match. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKMatchmakerViewController : NSViewController <GKViewController>

- (id)initWithMatchRequest:(GKMatchRequest *)request;
- (id)initWithInvite:(GKInvite *)invite;

@property(nonatomic, assign) id <GKMatchmakerViewControllerDelegate> matchmakerDelegate;
@property(nonatomic, readonly, retain) GKMatchRequest *matchRequest;
@property(nonatomic, assign, getter=isHosted) BOOL hosted;
@property(nonatomic, copy) NSString *defaultInvitationMessage;

- (void)addPlayersToMatch:(GKMatch *)match;
- (void)setHostedPlayer:(NSString *)playerID connected:(BOOL)connected;
- (void)setHostedPlayerReady:(NSString *)playerID;

@end

/* The delegate of the matchmaker view controller. */
@protocol GKMatchmakerViewControllerDelegate <NSObject>
@required
- (void)matchmakerViewControllerWasCancelled:(GKMatchmakerViewController *)viewController;
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFailWithError:(NSError *)error;
@optional
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFindMatch:(GKMatch *)match;
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFindPlayers:(NSArray *)playerIDs;
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didReceiveAcceptFromHostedPlayer:(NSString *)playerID;
@end
