/*
 * EKRecurrenceEnd.h: the end of a recurrence rule.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>

/* The end of a recurrence rule: a date or a number of occurrences. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKRecurrenceEnd : NSObject <NSCopying>

+ (id)recurrenceEndWithEndDate:(NSDate *)endDate;
+ (id)recurrenceEndWithOccurrenceCount:(NSUInteger)occurrenceCount;

@property(readonly) NSDate *endDate;
@property(readonly) NSUInteger occurrenceCount;

@end
