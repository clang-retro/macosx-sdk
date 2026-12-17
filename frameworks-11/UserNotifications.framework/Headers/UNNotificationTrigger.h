/*
 * UNNotificationTrigger.h: the conditions that deliver a notification.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

/* The abstract class of all triggers. */
@interface UNNotificationTrigger : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly) BOOL repeats;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* The trigger of a notification that the push service sent. */
@interface UNPushNotificationTrigger : UNNotificationTrigger
@end

/* A trigger that fires after a time interval. */
@interface UNTimeIntervalNotificationTrigger : UNNotificationTrigger
@property (nonatomic, readonly) NSTimeInterval timeInterval;
+ (instancetype)triggerWithTimeInterval:(NSTimeInterval)timeInterval repeats:(BOOL)repeats;
- (NSDate *)nextTriggerDate;
@end

/* A trigger that fires at a date and time. */
@interface UNCalendarNotificationTrigger : UNNotificationTrigger
@property (nonatomic, readonly, copy) NSDateComponents *dateComponents;
+ (instancetype)triggerWithDateMatchingComponents:(NSDateComponents *)dateComponents
		repeats:(BOOL)repeats;
- (NSDate *)nextTriggerDate;
@end
