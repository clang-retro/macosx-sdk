/*
 * VSSubscription.h: the subscription of the user to the app, and the
 * object that tells the system about it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Subscriber Account documentation.
 */
#import <VideoSubscriberAccount/VSFoundation.h>

/* The level of access that a subscription gives. */
enum {
	VSSubscriptionAccessLevelUnknown = 0,
	VSSubscriptionAccessLevelFreeWithAccount = 1,
	VSSubscriptionAccessLevelPaid = 2
};
typedef NSInteger VSSubscriptionAccessLevel;

/* A subscription. */
@interface VSSubscription : NSObject
@property (copy) NSDate *expirationDate;
@property VSSubscriptionAccessLevel accessLevel;
@property (copy) NSArray *tierIdentifiers;
@property (copy) NSString *billingIdentifier;
@end

/* The object that registers the subscription. */
@interface VSSubscriptionRegistrationCenter : NSObject
+ (VSSubscriptionRegistrationCenter *)defaultSubscriptionRegistrationCenter;
- (void)setCurrentSubscription:(VSSubscription *)currentSubscription;
@end
