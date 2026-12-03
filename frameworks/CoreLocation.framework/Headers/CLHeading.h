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
@interface CLHeading : NSObject <NSCopying, NSCoding>
/* The heading from magnetic north and from true north, and its accuracy. */
@property(readonly, nonatomic) CLLocationDirection magneticHeading;
@property(readonly, nonatomic) CLLocationDirection trueHeading;
@property(readonly, nonatomic) CLLocationDirection headingAccuracy;
/* The values of the magnetic field on the three axes. */
@property(readonly, nonatomic) CLHeadingComponentValue x;
@property(readonly, nonatomic) CLHeadingComponentValue y;
@property(readonly, nonatomic) CLHeadingComponentValue z;
/* The time of the heading. */
@property(readonly, nonatomic) NSDate *timestamp;
/* A description of the heading. */
- (NSString *)description;
@end

#endif
