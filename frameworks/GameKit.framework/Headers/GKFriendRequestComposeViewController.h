/*
 * GKFriendRequestComposeViewController.h: the view controller that sends friend requests.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDialogController.h>

@protocol GKFriendRequestComposeViewControllerDelegate;

/* Sends friend requests to other players. */
NS_CLASS_AVAILABLE_GK(10_8, 4_2)
@interface GKFriendRequestComposeViewController : NSViewController <GKViewController>

/* The maximum number of recipients of a request. */
+ (NSUInteger)maxNumberOfRecipients;

- (void)setMessage:(NSString *)message;
- (void)addRecipientsWithEmailAddresses:(NSArray *)emailAddresses;
- (void)addRecipientsWithPlayerIDs:(NSArray *)playerIDs;

@property(assign, nonatomic) id <GKFriendRequestComposeViewControllerDelegate> composeViewDelegate;

@end

/* The delegate of the friend request view controller. */
@protocol GKFriendRequestComposeViewControllerDelegate
- (void)friendRequestComposeViewControllerDidFinish:(GKFriendRequestComposeViewController *)viewController;
@end
