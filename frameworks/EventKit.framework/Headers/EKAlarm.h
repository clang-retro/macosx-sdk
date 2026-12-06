/*
 * EKAlarm.h: an alarm of a calendar item.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>

@class EKStructuredLocation;

/* An alarm. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKAlarm : EKObject <NSCopying>

/* Return an alarm at DATE. */
+ (EKAlarm *)alarmWithAbsoluteDate:(NSDate *)date;
/* Return an alarm at OFFSET seconds from the start of the item. */
+ (EKAlarm *)alarmWithRelativeOffset:(NSTimeInterval)offset;

@property NSTimeInterval relativeOffset;
@property(copy) NSDate *absoluteDate;
@property(copy) EKStructuredLocation *structuredLocation;
@property EKAlarmProximity proximity;
@property(readonly) EKAlarmType type;
@property(copy) NSString *emailAddress;
@property(copy) NSString *soundName;
@property(copy) NSURL *url;

@end
