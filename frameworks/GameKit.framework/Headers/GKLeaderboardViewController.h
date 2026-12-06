/*
 * GKLeaderboardViewController.h: the view controller of a leaderboard.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>
#import <GameKit/GKGameCenterViewController.h>
#import <GameKit/GKLeaderboard.h>

@protocol GKLeaderboardViewControllerDelegate;

/* Shows a leaderboard. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKLeaderboardViewController : GKGameCenterViewController
@property(assign, nonatomic) GKLeaderboardTimeScope timeScope;
@property(retain, nonatomic) NSString *category;
@property(assign, nonatomic) id <GKLeaderboardViewControllerDelegate> leaderboardDelegate;
@end

/* The delegate of the leaderboard view controller. */
@protocol GKLeaderboardViewControllerDelegate <NSObject>
@required
- (void)leaderboardViewControllerDidFinish:(GKLeaderboardViewController *)viewController;
@end
