/*
 * GKTurnBasedMatchmakerViewController.h: the view controller of the turn-based matches.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>
#import <GameKit/GKMatchmaker.h>
#import <GameKit/GKTurnBasedMatch.h>

@protocol GKTurnBasedMatchmakerViewControllerDelegate;

/* Finds and shows turn-based matches. */
NS_CLASS_AVAILABLE_GK(10_8, 5_0)
@interface GKTurnBasedMatchmakerViewController : NSViewController <GKViewController>

- (id)initWithMatchRequest:(GKMatchRequest *)request;

@property(nonatomic, assign) id <GKTurnBasedMatchmakerViewControllerDelegate> turnBasedMatchmakerDelegate;
@property(nonatomic, assign) BOOL showExistingMatches;

@end

/* The delegate of the turn-based matchmaker view controller. */
@protocol GKTurnBasedMatchmakerViewControllerDelegate <NSObject>
@required
- (void)turnBasedMatchmakerViewControllerWasCancelled:(GKTurnBasedMatchmakerViewController *)viewController;
- (void)turnBasedMatchmakerViewController:(GKTurnBasedMatchmakerViewController *)viewController didFailWithError:(NSError *)error;
- (void)turnBasedMatchmakerViewController:(GKTurnBasedMatchmakerViewController *)viewController didFindMatch:(GKTurnBasedMatch *)match;
- (void)turnBasedMatchmakerViewController:(GKTurnBasedMatchmakerViewController *)viewController playerQuitForMatch:(GKTurnBasedMatch *)match;
@end
