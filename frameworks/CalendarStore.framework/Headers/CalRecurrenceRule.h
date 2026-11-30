/*
 * CalRecurrenceRule.h: the rules that repeat an event.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>

/* The interval of a rule when none is given (1). */
extern const NSUInteger CalDefaultRecurrenceInterval;

/* The unit of a recurrence. */
enum {
	CalRecurrenceDaily,
	CalRecurrenceWeekly,
	CalRecurrenceMonthly,
	CalRecurrenceYearly
};
typedef NSUInteger CalRecurrenceType;

/* The end of a recurrence: a date or a number of occurrences. */
@interface CalRecurrenceEnd : NSObject <NSCopying>
{
@private
	id _reserved1;
	NSUInteger _reserved2;
	BOOL _reserved3;
}
+ (id)recurrenceEndWithEndDate:(NSDate *)endDate;
+ (id)recurrenceEndWithOccurrenceCount:(NSUInteger)occurrenceCount;
- (BOOL)usesEndDate;
- (NSDate *)endDate;
- (NSUInteger)occurrenceCount;
@end

/* A day of the week in a week of the month ("the second Monday").
   dayOfTheWeek is 0 (Sunday) to 6. weekNumber is 1 to 5, or -1 to -5
   from the end of the month. */
@interface CalNthWeekDay : NSObject
{
@private
	NSUInteger _reserved1;
	NSInteger _reserved2;
}
- (NSUInteger)dayOfTheWeek;
- (NSInteger)weekNumber;
@end

@interface CalRecurrenceRule : NSObject <NSCopying>
{
@private
	id _reserved[10];
}
- (id)initDailyRecurrenceWithInterval:(NSUInteger)interval end:(CalRecurrenceEnd *)end;
- (id)initWeeklyRecurrenceWithInterval:(NSUInteger)interval end:(CalRecurrenceEnd *)end;
- (id)initWeeklyRecurrenceWithInterval:(NSUInteger)interval forDaysOfTheWeek:(NSArray *)days
    end:(CalRecurrenceEnd *)end;
- (id)initMonthlyRecurrenceWithInterval:(NSUInteger)interval end:(CalRecurrenceEnd *)end;
- (id)initMonthlyRecurrenceWithInterval:(NSUInteger)interval forDaysOfTheMonth:(NSArray *)monthDays
    end:(CalRecurrenceEnd *)end;
- (id)initMonthlyRecurrenceWithInterval:(NSUInteger)interval forDayOfTheWeek:(NSUInteger)weekDay
    forWeekOfTheMonth:(NSInteger)monthWeek end:(CalRecurrenceEnd *)end;
- (id)initYearlyRecurrenceWithInterval:(NSUInteger)interval end:(CalRecurrenceEnd *)end;
- (id)initYearlyRecurrenceWithInterval:(NSUInteger)interval forMonthsOfTheYear:(NSArray *)months
    end:(CalRecurrenceEnd *)end;
- (id)initYearlyRecurrenceWithInterval:(NSUInteger)interval forDayOfTheWeek:(NSUInteger)weekDay
    forWeekOfTheMonth:(NSInteger)monthWeek forMonthsOfTheYear:(NSArray *)months
    end:(CalRecurrenceEnd *)end;

- (CalRecurrenceType)recurrenceType;
- (NSUInteger)recurrenceInterval;
- (NSUInteger)firstDayOfTheWeek;
- (CalRecurrenceEnd *)recurrenceEnd;
- (NSArray *)daysOfTheWeek;
- (NSArray *)daysOfTheMonth;
- (NSArray *)nthWeekDaysOfTheMonth;
- (NSArray *)monthsOfTheYear;
@end
