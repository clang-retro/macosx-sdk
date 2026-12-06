/*
 * GKGameCenterViewController.h: the view controller of the Game Center content.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>
#import <GameKit/GKLeaderboard.h>

@protocol GKGameCenterControllerDelegate;

/* The content that the Game Center view controller shows. */
enum {
	GKGameCenterViewControllerStateDefault = -1,
	GKGameCenterViewControllerStateLeaderboards,
	GKGameCenterViewControllerStateAchievements,
	GKGameCenterViewControllerStateChallenges
};
typedef NSInteger GKGameCenterViewControllerState;

/* Shows the leaderboards, achievements and challenges. */
NS_CLASS_AVAILABLE_GK(10_8, 6_0)
@interface GKGameCenterViewController : NSViewController <GKViewController>

@property(assign, nonatomic) id <GKGameCenterControllerDelegate> gameCenterDelegate;
@property(nonatomic) GKGameCenterViewControllerState viewState;
@property(nonatomic) GKLeaderboardTimeScope leaderboardTimeScope;
@property(nonatomic, retain) NSString *leaderboardCategory;

@end

/* The delegate of the Game Center view controller. */
@protocol GKGameCenterControllerDelegate <NSObject>
- (void)gameCenterViewControllerDidFinish:(GKGameCenterViewController *)gameCenterViewController;
@end
