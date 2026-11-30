/*
 * CalEvent.h: an event of a calendar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>
#import <CalendarStore/CalCalendarItem.h>
#import <CalendarStore/CalRecurrenceRule.h>

/* The occurrences of a repeating event that a change applies to. */
typedef enum {
	CalSpanThisEvent,
	CalSpanFutureEvents,
	CalSpanAllEvents
} CalSpan;

@interface CalEvent : CalCalendarItem
{
@private
	id _eventReserved[8];
}
+ (id)event;
- (BOOL)isAllDay;
- (void)setIsAllDay:(BOOL)isAllDay;
- (NSDate *)startDate;
- (void)setStartDate:(NSDate *)startDate;
- (NSDate *)endDate;
- (void)setEndDate:(NSDate *)endDate;
- (NSString *)location;
- (void)setLocation:(NSString *)location;
- (CalRecurrenceRule *)recurrenceRule;
- (void)setRecurrenceRule:(CalRecurrenceRule *)recurrenceRule;
- (NSArray *)attendees;
/* YES when the occurrence is changed from the rule of the event. */
- (BOOL)isDetached;
- (NSDate *)occurrence;
@end
