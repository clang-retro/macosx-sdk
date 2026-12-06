/*
 * EKRecurrenceDayOfWeek.h: a day of the week in a recurrence rule.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>
#import <EventKit/EKTypes.h>

/* A day of the week, and optionally its week number. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKRecurrenceDayOfWeek : NSObject <NSCopying>

+ (id)dayOfWeek:(NSInteger)dayOfTheWeek;
+ (id)dayOfWeek:(NSInteger)dayOfTheWeek weekNumber:(NSInteger)weekNumber;
- (id)initWithDayOfTheWeek:(NSInteger)dayOfTheWeek weekNumber:(NSInteger)weekNumber;

@property(readonly) NSInteger dayOfTheWeek;
@property(readonly) NSInteger weekNumber;

@end
