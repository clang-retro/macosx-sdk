/*
 * EKReminder.h: a reminder.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKCalendarItem.h>

@class EKEventStore;

/* A reminder. */
EVENTKIT_CLASS_AVAILABLE(10_8, 6_0)
@interface EKReminder : EKCalendarItem

/* Return a new reminder in EVENTSTORE. */
+ (EKReminder *)reminderWithEventStore:(EKEventStore *)eventStore;

@property(copy) NSDateComponents *startDateComponents;
@property(copy) NSDateComponents *dueDateComponents;
@property(getter=isCompleted) BOOL completed;
@property(copy) NSDate *completionDate;
@property NSUInteger priority;

@end
