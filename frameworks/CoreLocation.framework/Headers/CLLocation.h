/*
 * CLLocation.h: a geographical location, with its coordinate, altitude
 * and accuracy.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

/* The 10.7 headers mark these properties nonatomic. The 10.6 headers
 * use the default (atomic). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define _RETRO_CL_NONATOMIC , nonatomic
#else
#define _RETRO_CL_NONATOMIC
#endif

/* A latitude or longitude in degrees (WGS 84). */
typedef double CLLocationDegrees;
/* An accuracy in meters. */
typedef double CLLocationAccuracy;
/* A speed in meters per second. */
typedef double CLLocationSpeed;
/* A direction in degrees from true north. */
typedef double CLLocationDirection;
/* A distance in meters. */
typedef double CLLocationDistance;

/* A latitude and a longitude. */
typedef struct {
	CLLocationDegrees latitude;
	CLLocationDegrees longitude;
} CLLocationCoordinate2D;

/* A distance filter that sends all the changes of the location. */
extern const CLLocationDistance kCLDistanceFilterNone;

/* The accuracies that a location manager can try to get. */
extern const CLLocationAccuracy kCLLocationAccuracyBest;
extern const CLLocationAccuracy kCLLocationAccuracyNearestTenMeters;
extern const CLLocationAccuracy kCLLocationAccuracyHundredMeters;
extern const CLLocationAccuracy kCLLocationAccuracyKilometer;
extern const CLLocationAccuracy kCLLocationAccuracyThreeKilometers;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The best accuracy, for navigation. */
extern const CLLocationAccuracy kCLLocationAccuracyBestForNavigation
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* A coordinate that is not valid. */
extern const CLLocationCoordinate2D kCLLocationCoordinate2DInvalid
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#ifdef __cplusplus
extern "C" {
#endif
/* Tell if the coordinate COORD is valid. */
BOOL CLLocationCoordinate2DIsValid(CLLocationCoordinate2D coord) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Make a coordinate from LATITUDE and LONGITUDE. */
CLLocationCoordinate2D CLLocationCoordinate2DMake(CLLocationDegrees latitude, CLLocationDegrees longitude)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#ifdef __cplusplus
}
#endif
#endif

/* A location. */
@interface CLLocation : NSObject <NSCopying, NSCoding>
/* Make a location at LATITUDE and LONGITUDE. */
- (id)initWithLatitude:(CLLocationDegrees)latitude longitude:(CLLocationDegrees)longitude;
/* Make a location with all its values. */
- (id)initWithCoordinate:(CLLocationCoordinate2D)coordinate altitude:(CLLocationDistance)altitude
      horizontalAccuracy:(CLLocationAccuracy)hAccuracy verticalAccuracy:(CLLocationAccuracy)vAccuracy
               timestamp:(NSDate *)timestamp;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Make a location with all its values, the course and the speed too. */
- (id)initWithCoordinate:(CLLocationCoordinate2D)coordinate altitude:(CLLocationDistance)altitude
      horizontalAccuracy:(CLLocationAccuracy)hAccuracy verticalAccuracy:(CLLocationAccuracy)vAccuracy
                  course:(CLLocationDirection)course speed:(CLLocationSpeed)speed
               timestamp:(NSDate *)timestamp AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
/* The coordinate, the altitude and their accuracies. A negative
 * accuracy tells that the value is not valid. */
@property(readonly _RETRO_CL_NONATOMIC) CLLocationCoordinate2D coordinate;
@property(readonly _RETRO_CL_NONATOMIC) CLLocationDistance altitude;
@property(readonly _RETRO_CL_NONATOMIC) CLLocationAccuracy horizontalAccuracy;
@property(readonly _RETRO_CL_NONATOMIC) CLLocationAccuracy verticalAccuracy;
/* The course and the speed. A negative value is not valid. */
@property(readonly _RETRO_CL_NONATOMIC) CLLocationDirection course;
@property(readonly _RETRO_CL_NONATOMIC) CLLocationSpeed speed;
/* The time of the location. */
@property(readonly _RETRO_CL_NONATOMIC) NSDate *timestamp;
/* A description of the location. */
- (NSString *)description;
/* Give the distance to the location LOCATION. */
- (CLLocationDistance)distanceFromLocation:(const CLLocation *)location;
/* The old name of distanceFromLocation:. */
- (CLLocationDistance)getDistanceFrom:(const CLLocation *)location;
@end

#undef _RETRO_CL_NONATOMIC
