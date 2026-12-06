/*
 * GKAchievementViewController.h: the view controller of the achievements.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>
#import <GameKit/GKGameCenterViewController.h>

@protocol GKAchievementViewControllerDelegate;

/* Shows the achievements of the local player. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKAchievementViewController : GKGameCenterViewController
@property(assign, nonatomic) id <GKAchievementViewControllerDelegate> achievementDelegate;
@end

/* The delegate of the achievement view controller. */
@protocol GKAchievementViewControllerDelegate <NSObject>
@required
- (void)achievementViewControllerDidFinish:(GKAchievementViewController *)viewController;
@end
