/*
 * EKEventStore.h: the database of the calendars, events and reminders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>
#import <EventKit/EKTypes.h>

@class EKCalendar, EKEvent, EKReminder, EKSource, EKCalendarItem;

/* What a change to a recurring event changes. */
enum {
	EKSpanThisEvent,
	EKSpanFutureEvents
};
typedef NSInteger EKSpan;

typedef void (^EKEventSearchCallback)(EKEvent *event, BOOL *stop);
typedef void (^EKEventStoreRequestAccessCompletionHandler)(BOOL granted, NSError *error);

/* Gives access to the calendar data of the user. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKEventStore : NSObject

/* Return the authorization of the application for ENTITYTYPE. */
+ (EKAuthorizationStatus)authorizationStatusForEntityType:(EKEntityType)entityType;

/* Initialize with access to the entities of ENTITYTYPES. */
- (id)initWithAccessToEntityTypes:(EKEntityMask)entityTypes;
/* Ask the user for access to the entities of ENTITYTYPE. */
- (void)requestAccessToEntityType:(EKEntityType)entityType completion:(EKEventStoreRequestAccessCompletionHandler)completion;

@property(readonly) NSString *eventStoreIdentifier;
@property(readonly) NSArray *sources;
@property(readonly) EKCalendar *defaultCalendarForNewEvents;

- (EKSource *)sourceWithIdentifier:(NSString *)identifier;
- (NSArray *)calendarsForEntityType:(EKEntityType)entityType;
- (EKCalendar *)defaultCalendarForNewReminders;
- (EKCalendar *)calendarWithIdentifier:(NSString *)identifier;
- (BOOL)saveCalendar:(EKCalendar *)calendar commit:(BOOL)commit error:(NSError **)error;
- (BOOL)removeCalendar:(EKCalendar *)calendar commit:(BOOL)commit error:(NSError **)error;
- (EKCalendarItem *)calendarItemWithIdentifier:(NSString *)identifier;
- (NSArray *)calendarItemsWithExternalIdentifier:(NSString *)externalIdentifier;
- (BOOL)saveEvent:(EKEvent *)event span:(EKSpan)span commit:(BOOL)commit error:(NSError **)error;
- (BOOL)removeEvent:(EKEvent *)event span:(EKSpan)span commit:(BOOL)commit error:(NSError **)error;
- (EKEvent *)eventWithIdentifier:(NSString *)identifier;
- (NSArray *)eventsMatchingPredicate:(NSPredicate *)predicate;
- (void)enumerateEventsMatchingPredicate:(NSPredicate *)predicate usingBlock:(EKEventSearchCallback)block;
- (NSPredicate *)predicateForEventsWithStartDate:(NSDate *)startDate endDate:(NSDate *)endDate calendars:(NSArray *)calendars;
- (BOOL)saveReminder:(EKReminder *)reminder commit:(BOOL)commit error:(NSError **)error;
- (BOOL)removeReminder:(EKReminder *)reminder commit:(BOOL)commit error:(NSError **)error;
- (id)fetchRemindersMatchingPredicate:(NSPredicate *)predicate completion:(void (^)(NSArray *reminders))completion;
- (void)cancelFetchRequest:(id)fetchIdentifier;
- (NSPredicate *)predicateForRemindersInCalendars:(NSArray *)calendars;
- (NSPredicate *)predicateForIncompleteRemindersWithDueDateStarting:(NSDate *)startDate ending:(NSDate *)endDate calendars:(NSArray *)calendars;
- (NSPredicate *)predicateForCompletedRemindersWithCompletionDateStarting:(NSDate *)startDate ending:(NSDate *)endDate calendars:(NSArray *)calendars;
- (BOOL)commit:(NSError **)error;
- (void)reset;
- (void)refreshSourcesIfNecessary;

@end

/* Posted when the database changes. */
EVENTKIT_EXTERN NSString *const EKEventStoreChangedNotification;
