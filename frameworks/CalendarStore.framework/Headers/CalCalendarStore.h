/*
 * CalCalendarStore.h: the store of the calendars, events and tasks of
 * the user, its queries and its notifications.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>
#import <CalendarStore/CalCalendar.h>
#import <CalendarStore/CalEvent.h>
#import <CalendarStore/CalTask.h>

/* Posted when this process (the first name) or another process
   (Externally) changes the calendars, events or tasks. */
extern NSString * const CalCalendarsChangedNotification;
extern NSString * const CalCalendarsChangedExternallyNotification;
extern NSString * const CalEventsChangedNotification;
extern NSString * const CalEventsChangedExternallyNotification;
extern NSString * const CalTasksChangedNotification;
extern NSString * const CalTasksChangedExternallyNotification;

/* The keys of the user info of the notifications. */
extern NSString * const CalSenderProcessIDKey;
extern NSString * const CalUserUIDKey;
extern NSString * const CalInsertedRecordsKey;
extern NSString * const CalUpdatedRecordsKey;
extern NSString * const CalDeletedRecordsKey;

@interface CalCalendarStore : NSObject
{
	void *_retro_CalCalendarStore_reserved[1];
}
+ (CalCalendarStore *)defaultCalendarStore;

/* Calendars. */
- (NSArray *)calendars;
- (CalCalendar *)calendarWithUID:(NSString *)uid;
- (BOOL)saveCalendar:(CalCalendar *)calendar error:(NSError **)error;
- (BOOL)removeCalendar:(CalCalendar *)calendar error:(NSError **)error;

/* Events. */
- (NSArray *)eventsWithPredicate:(NSPredicate *)predicate;
- (CalEvent *)eventWithUID:(NSString *)uid occurrence:(NSDate *)date;
- (BOOL)saveEvent:(CalEvent *)event span:(CalSpan)span error:(NSError **)error;
- (BOOL)removeEvent:(CalEvent *)event span:(CalSpan)span error:(NSError **)error;

/* Tasks. */
- (NSArray *)tasksWithPredicate:(NSPredicate *)predicate;
- (CalTask *)taskWithUID:(NSString *)uid;
- (BOOL)saveTask:(CalTask *)task error:(NSError **)error;
- (BOOL)removeTask:(CalTask *)task error:(NSError **)error;

/* Predicates for the queries. */
+ (NSPredicate *)eventPredicateWithStartDate:(NSDate *)startDate endDate:(NSDate *)endDate
    calendars:(NSArray *)calendars;
+ (NSPredicate *)eventPredicateWithStartDate:(NSDate *)startDate endDate:(NSDate *)endDate
    UID:(NSString *)uid calendars:(NSArray *)calendars;
+ (NSPredicate *)taskPredicateWithCalendars:(NSArray *)calendars;
+ (NSPredicate *)taskPredicateWithUncompletedTasks:(NSArray *)calendars;
+ (NSPredicate *)taskPredicateWithUncompletedTasksDueBefore:(NSDate *)dueDate
    calendars:(NSArray *)calendars;
+ (NSPredicate *)taskPredicateWithTasksCompletedSince:(NSDate *)completedSince
    calendars:(NSArray *)calendars;
@end
