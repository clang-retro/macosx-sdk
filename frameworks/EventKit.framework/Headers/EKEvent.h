/*
 * EKEvent.h: an event of a calendar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKCalendarItem.h>

@class EKEventStore, EKParticipant, EKStructuredLocation;

/* The availability of the user during an event. */
enum {
	EKEventAvailabilityNotSupported = -1,
	EKEventAvailabilityBusy = 0,
	EKEventAvailabilityFree,
	EKEventAvailabilityTentative,
	EKEventAvailabilityUnavailable
};
typedef NSInteger EKEventAvailability;

/* The status of an event. */
enum {
	EKEventStatusNone = 0,
	EKEventStatusConfirmed,
	EKEventStatusTentative,
	EKEventStatusCanceled
};
typedef NSInteger EKEventStatus;

/* An event. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKEvent : EKCalendarItem

/* Return a new event in EVENTSTORE. */
+ (EKEvent *)eventWithEventStore:(EKEventStore *)eventStore;

@property(readonly) NSString *eventIdentifier;
@property(getter=isAllDay) BOOL allDay;
@property(copy) NSDate *startDate;
@property(copy) NSDate *endDate;
@property(readonly) EKParticipant *organizer;
@property EKEventAvailability availability;
@property(readonly) EKEventStatus status;
@property(readonly) BOOL isDetached;
@property(readonly) NSDate *occurrenceDate;
@property(copy) EKStructuredLocation *structuredLocation;
@property(readonly) NSString *birthdayPersonUniqueID;

/* Compare the start dates of the receiver and OTHER. */
- (NSComparisonResult)compareStartDateWithEvent:(EKEvent *)other;
/* Read the event again; return NO when it is gone. */
- (BOOL)refresh;

@end
