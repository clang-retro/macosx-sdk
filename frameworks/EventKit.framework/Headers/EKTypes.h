/*
 * EKTypes.h: the types of the EventKit framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>

/* The authorization of the application to use the calendar data. */
enum {
	EKAuthorizationStatusNotDetermined = 0,
	EKAuthorizationStatusRestricted,
	EKAuthorizationStatusDenied,
	EKAuthorizationStatusAuthorized
};
typedef NSInteger EKAuthorizationStatus;

/* The days of the week, 1 for Sunday. */
enum {
	EKSunday = 1,
	EKMonday,
	EKTuesday,
	EKWednesday,
	EKThursday,
	EKFriday,
	EKSaturday
};
typedef NSInteger EKWeekday;

/* The frequency of a recurrence rule. */
enum {
	EKRecurrenceFrequencyDaily,
	EKRecurrenceFrequencyWeekly,
	EKRecurrenceFrequencyMonthly,
	EKRecurrenceFrequencyYearly
};
typedef NSInteger EKRecurrenceFrequency;

/* The kind of a participant. */
enum {
	EKParticipantTypeUnknown,
	EKParticipantTypePerson,
	EKParticipantTypeRoom,
	EKParticipantTypeResource,
	EKParticipantTypeGroup
};
typedef NSInteger EKParticipantType;

/* The role of a participant. */
enum {
	EKParticipantRoleUnknown,
	EKParticipantRoleRequired,
	EKParticipantRoleOptional,
	EKParticipantRoleChair,
	EKParticipantRoleNonParticipant
};
typedef NSInteger EKParticipantRole;

/* The status of a participant. */
enum {
	EKParticipantStatusUnknown,
	EKParticipantStatusPending,
	EKParticipantStatusAccepted,
	EKParticipantStatusDeclined,
	EKParticipantStatusTentative,
	EKParticipantStatusDelegated,
	EKParticipantStatusCompleted,
	EKParticipantStatusInProcess
};
typedef NSInteger EKParticipantStatus;

/* The kind of a calendar. */
enum {
	EKCalendarTypeLocal,
	EKCalendarTypeCalDAV,
	EKCalendarTypeExchange,
	EKCalendarTypeSubscription,
	EKCalendarTypeBirthday
};
typedef NSInteger EKCalendarType;

/* The event availabilities that a calendar supports. */
enum {
	EKCalendarEventAvailabilityNone = 0,
	EKCalendarEventAvailabilityBusy = (1 << 0),
	EKCalendarEventAvailabilityFree = (1 << 1),
	EKCalendarEventAvailabilityTentative = (1 << 2),
	EKCalendarEventAvailabilityUnavailable = (1 << 3)
};
typedef NSUInteger EKCalendarEventAvailabilityMask;

/* The kind of a source. */
enum {
	EKSourceTypeLocal,
	EKSourceTypeExchange,
	EKSourceTypeCalDAV,
	EKSourceTypeMobileMe,
	EKSourceTypeSubscribed,
	EKSourceTypeBirthdays
};
typedef NSInteger EKSourceType;

/* The kinds of entities that a calendar has. */
enum {
	EKEntityTypeEvent,
	EKEntityTypeReminder
};
typedef NSUInteger EKEntityType;

/* The masks of the entity kinds. */
enum {
	EKEntityMaskEvent = (1 << EKEntityTypeEvent),
	EKEntityMaskReminder = (1 << EKEntityTypeReminder)
};
typedef NSUInteger EKEntityMask;

/* The proximity of a location alarm. */
enum {
	EKAlarmProximityNone,
	EKAlarmProximityEnter,
	EKAlarmProximityLeave
};
typedef NSInteger EKAlarmProximity;

/* The kind of an alarm. */
enum {
	EKAlarmTypeDisplay,
	EKAlarmTypeAudio,
	EKAlarmTypeProcedure,
	EKAlarmTypeEmail
};
typedef NSInteger EKAlarmType;
