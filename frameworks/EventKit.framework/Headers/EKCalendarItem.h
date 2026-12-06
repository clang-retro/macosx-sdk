/*
 * EKCalendarItem.h: the base class of events and reminders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>

@class EKCalendar, EKRecurrenceRule, EKAlarm, EKParticipant;

/* An item of a calendar: an event or a reminder. */
EVENTKIT_CLASS_AVAILABLE(10_8, 5_0)
@interface EKCalendarItem : EKObject

@property(readonly) NSString *calendarItemIdentifier;
@property(readonly) NSString *calendarItemExternalIdentifier;
@property(retain) EKCalendar *calendar;
@property(copy) NSString *title;
@property(copy) NSString *location;
@property(copy) NSString *notes;
@property(copy) NSURL *URL;
@property(readonly) NSDate *lastModifiedDate;
@property(readonly) NSDate *creationDate;
@property(copy) NSTimeZone *timeZone;
@property(readonly) BOOL hasAlarms;
@property(readonly) BOOL hasRecurrenceRules;
@property(readonly) BOOL hasAttendees;
@property(readonly) BOOL hasNotes;
@property(readonly) NSArray *attendees;
@property(copy) NSArray *alarms;
@property(copy) NSArray *recurrenceRules;

- (void)addAlarm:(EKAlarm *)alarm;
- (void)removeAlarm:(EKAlarm *)alarm;
- (void)addRecurrenceRule:(EKRecurrenceRule *)rule;
- (void)removeRecurrenceRule:(EKRecurrenceRule *)rule;

@end
