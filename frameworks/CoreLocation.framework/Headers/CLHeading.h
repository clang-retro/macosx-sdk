/*
 * CLHeading.h: a heading (a direction) of the device (Mac OS X 10.7
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreLocation/CLLocation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A value of the magnetic field in microteslas. */
typedef double CLHeadingComponentValue;

/* A heading filter that sends all the changes of the heading. */
extern const CLLocationDegrees kCLHeadingFilterNone AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* A heading. */
@interface CLHeading : NSObject <NSCopying, NSCoding> {
@private
	id _retro_CLHeading_reserved[1];
}
/* The heading from magnetic north and from true north, and its accuracy. */
- (CLLocationDirection)magneticHeading;
- (CLLocationDirection)trueHeading;
- (CLLocationDirection)headingAccuracy;
/* The values of the magnetic field on the three axes. */
- (CLHeadingComponentValue)x;
- (CLHeadingComponentValue)y;
- (CLHeadingComponentValue)z;
/* The time of the heading. */
- (NSDate *)timestamp;
/* A description of the heading. */
- (NSString *)description;
@end

#endif
