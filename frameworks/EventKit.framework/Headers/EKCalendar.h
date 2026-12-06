/*
 * EKCalendar.h: a calendar of events or reminders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>

@class EKEventStore, EKSource, NSColor;

/* A calendar. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKCalendar : EKObject

/* Return a new calendar for ENTITYTYPE in EVENTSTORE. */
+ (EKCalendar *)calendarForEntityType:(EKEntityType)entityType eventStore:(EKEventStore *)eventStore;

@property(retain) EKSource *source;
@property(readonly) NSString *calendarIdentifier;
@property(copy) NSString *title;
@property(readonly) EKCalendarType type;
@property(readonly) BOOL allowsContentModifications;
@property(readonly, getter=isSubscribed) BOOL subscribed;
@property(readonly, getter=isImmutable) BOOL immutable;
@property(copy) NSColor *color;
@property(readonly) EKCalendarEventAvailabilityMask supportedEventAvailabilities;
@property(readonly) EKEntityMask allowedEntityTypes;

@end
