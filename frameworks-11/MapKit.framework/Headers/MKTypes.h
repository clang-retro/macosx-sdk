/*
 * MKTypes.h: the map types and the errors of MapKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#ifndef MKTypes_h
#define MKTypes_h

#import <MapKit/MKFoundation.h>

/* The kind of map that a map view shows. */
enum {
	MKMapTypeStandard = 0,
	MKMapTypeSatellite = 1,
	MKMapTypeHybrid = 2,
	MKMapTypeSatelliteFlyover = 3,
	MKMapTypeHybridFlyover = 4,
	MKMapTypeMutedStandard = 5
};
typedef NSUInteger MKMapType;

/* The error domain of MapKit. */
MK_EXTERN NSString * const MKErrorDomain;

enum {
	MKErrorUnknown = 1,
	MKErrorServerFailure = 2,
	MKErrorLoadingThrottled = 3,
	MKErrorPlacemarkNotFound = 4,
	MKErrorDirectionsNotFound = 5
};
typedef NSUInteger MKErrorCode;

/* The kind of transport of a route. */
enum {
	MKDirectionsTransportTypeAutomobile = 1 << 0,
	MKDirectionsTransportTypeWalking = 1 << 1,
	MKDirectionsTransportTypeTransit = 1 << 2,
	MKDirectionsTransportTypeAny = 0x0FFFFFFF
};
typedef NSUInteger MKDirectionsTransportType;

/* How the map view follows the location of the user. */
enum {
	MKUserTrackingModeNone = 0,
	MKUserTrackingModeFollow = 1,
	MKUserTrackingModeFollowWithHeading = 2
};
typedef NSInteger MKUserTrackingMode;

#endif
