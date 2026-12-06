/*
 * EKStructuredLocation.h: a location with a geographic position.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>

@class CLLocation;

/* A location for an alarm or an event. */
EVENTKIT_CLASS_AVAILABLE(10_8, 6_0)
@interface EKStructuredLocation : EKObject <NSCopying>

/* Return a location with TITLE. */
+ (EKStructuredLocation *)locationWithTitle:(NSString *)title;

@property(retain) NSString *title;
@property(retain) CLLocation *geoLocation;
@property double radius;

@end
