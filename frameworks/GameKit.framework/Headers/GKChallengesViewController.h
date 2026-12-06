/*
 * GKChallengesViewController.h: the view controller of the challenges.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>

@protocol GKChallengesViewControllerDelegate;

/* Shows the challenges of the local player. */
NS_CLASS_AVAILABLE_GK(10_8, NA)
@interface GKChallengesViewController : NSViewController <GKViewController>
@property(assign, nonatomic) id <GKChallengesViewControllerDelegate> challengeDelegate;
@end

/* The delegate of the challenges view controller. */
@protocol GKChallengesViewControllerDelegate <NSObject>
@required
- (void)challengesViewControllerDidFinish:(GKChallengesViewController *)viewController;
@end
