/*
 * CalCalendarItem.h: the base class of events and tasks.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>
#import <CalendarStore/CalCalendar.h>
#import <CalendarStore/CalAlarm.h>

@interface CalCalendarItem : NSObject <NSCopying>
{
	void *_retro_CalCalendarItem_reserved[9];
}
- (CalCalendar *)calendar;
- (void)setCalendar:(CalCalendar *)calendar;
- (NSString *)notes;
- (void)setNotes:(NSString *)notes;
- (NSURL *)url;
- (void)setUrl:(NSURL *)url;
- (NSString *)title;
- (void)setTitle:(NSString *)title;
- (NSString *)uid;
- (NSDate *)dateStamp;

/* Alarms. */
- (NSArray *)alarms;
- (void)setAlarms:(NSArray *)alarms;
- (BOOL)hasAlarm;
- (NSDate *)nextAlarmDate;
- (void)addAlarm:(CalAlarm *)alarm;
- (void)addAlarms:(NSArray *)alarms;
- (void)removeAlarm:(CalAlarm *)alarm;
- (void)removeAlarms:(NSArray *)alarms;
@end
