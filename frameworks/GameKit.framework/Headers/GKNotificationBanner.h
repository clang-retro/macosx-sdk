/*
 * GKNotificationBanner.h: a banner that shows a message to the player.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* Shows a banner like those of Game Center. */
NS_CLASS_AVAILABLE_GK(10_8, 5_0)
@interface GKNotificationBanner : NSObject

/* Show a banner with TITLE and MESSAGE, then call HANDLER. */
+ (void)showBannerWithTitle:(NSString *)title message:(NSString *)message completionHandler:(void (^)(void))completionHandler;
/* Show a banner for DURATION seconds. */
+ (void)showBannerWithTitle:(NSString *)title message:(NSString *)message duration:(NSTimeInterval)duration completionHandler:(void (^)(void))completionHandler;

@end
