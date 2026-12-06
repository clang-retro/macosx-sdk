/*
 * EKError.h: the errors of the EventKit framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>

/* The domain of the errors of EventKit. */
EVENTKIT_EXTERN NSString *const EKErrorDomain;

/* The error codes. */
enum {
	EKErrorEventNotMutable,
	EKErrorNoCalendar,
	EKErrorNoStartDate,
	EKErrorNoEndDate,
	EKErrorDatesInverted,
	EKErrorInternalFailure,
	EKErrorCalendarReadOnly,
	EKErrorDurationGreaterThanRecurrence,
	EKErrorAlarmGreaterThanRecurrence,
	EKErrorStartDateTooFarInFuture,
	EKErrorStartDateCollidesWithOtherOccurrence,
	EKErrorObjectBelongsToDifferentStore,
	EKErrorInvitesCannotBeMoved,
	EKErrorInvalidSpan,
	EKErrorCalendarHasNoSource,
	EKErrorCalendarSourceCannotBeModified,
	EKErrorCalendarIsImmutable,
	EKErrorSourceDoesNotAllowCalendarAddDelete,
	EKErrorRecurringReminderRequiresDueDate,
	EKErrorStructuredLocationsNotSupported,
	EKErrorReminderLocationsNotSupported,
	EKErrorAlarmProximityNotSupported,
	EKErrorCalendarDoesNotAllowEvents,
	EKErrorCalendarDoesNotAllowReminders,
	EKErrorSourceDoesNotAllowReminders,
	EKErrorSourceDoesNotAllowEvents,
	EKErrorPriorityIsInvalid,
	EKErrorInvalidEntityType,
	EKErrorProcedureAlarmsNotMutable,
	EKErrorEventStoreNotAuthorized,
	EKErrorOSNotSupported,
	EKErrorLast
};
typedef NSInteger EKErrorCode;
