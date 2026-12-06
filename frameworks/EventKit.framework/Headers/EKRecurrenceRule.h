/*
 * EKRecurrenceRule.h: the recurrence rule of a calendar item.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>
#import <EventKit/EKRecurrenceEnd.h>
#import <EventKit/EKRecurrenceDayOfWeek.h>

/* How a calendar item repeats. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKRecurrenceRule : EKObject <NSCopying>

- (id)initRecurrenceWithFrequency:(EKRecurrenceFrequency)type interval:(NSInteger)interval end:(EKRecurrenceEnd *)end;
- (id)initRecurrenceWithFrequency:(EKRecurrenceFrequency)type interval:(NSInteger)interval daysOfTheWeek:(NSArray *)days daysOfTheMonth:(NSArray *)monthDays monthsOfTheYear:(NSArray *)months weeksOfTheYear:(NSArray *)weeksOfTheYear daysOfTheYear:(NSArray *)daysOfTheYear setPositions:(NSArray *)setPositions end:(EKRecurrenceEnd *)end;

@property(readonly) NSString *calendarIdentifier;
@property(copy) EKRecurrenceEnd *recurrenceEnd;
@property(readonly) EKRecurrenceFrequency frequency;
@property(readonly) NSInteger interval;
@property(readonly) NSInteger firstDayOfTheWeek;
@property(readonly) NSArray *daysOfTheWeek;
@property(readonly) NSArray *daysOfTheMonth;
@property(readonly) NSArray *daysOfTheYear;
@property(readonly) NSArray *weeksOfTheYear;
@property(readonly) NSArray *monthsOfTheYear;
@property(readonly) NSArray *setPositions;

@end
