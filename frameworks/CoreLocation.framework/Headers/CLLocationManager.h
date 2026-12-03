/*
 * CLLocationManager.h: the object that sends the location (and, from
 * Mac OS X 10.7, the heading) of the computer to its delegate.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreLocation/CLLocation.h>

/* The 10.7 headers mark these properties nonatomic. The 10.6 headers
 * use the default (atomic). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define _RETRO_CL_NONATOMIC , nonatomic
#else
#define _RETRO_CL_NONATOMIC
#endif

@protocol CLLocationManagerDelegate;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class CLHeading, CLRegion;

/* The orientations of the device, for the heading. */
typedef enum {
	CLDeviceOrientationUnknown = 0,
	CLDeviceOrientationPortrait,
	CLDeviceOrientationPortraitUpsideDown,
	CLDeviceOrientationLandscapeLeft,
	CLDeviceOrientationLandscapeRight,
	CLDeviceOrientationFaceUp,
	CLDeviceOrientationFaceDown
} CLDeviceOrientation;

/* The authorization of the application to use location services. */
typedef enum {
	kCLAuthorizationStatusNotDetermined = 0,
	kCLAuthorizationStatusRestricted,
	kCLAuthorizationStatusDenied,
	kCLAuthorizationStatusAuthorized
} CLAuthorizationStatus;
#endif

/* A location manager. */
@interface CLLocationManager : NSObject
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
{
@private
	id _retro_CLLocationManager_reserved[1];
}
#endif
/* Tell if the user enabled location services. */
+ (BOOL)locationServicesEnabled;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Tell which services the computer has, and the authorization of the application. */
+ (BOOL)headingAvailable AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
+ (BOOL)significantLocationChangeMonitoringAvailable AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
+ (BOOL)regionMonitoringAvailable AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
+ (BOOL)regionMonitoringEnabled AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
+ (CLAuthorizationStatus)authorizationStatus AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
/* The delegate, which gets the messages of CLLocationManagerDelegate. */
@property(assign _RETRO_CL_NONATOMIC) id<CLLocationManagerDelegate> delegate;
/* The old instance form of +locationServicesEnabled. */
@property(readonly _RETRO_CL_NONATOMIC) BOOL locationServicesEnabled;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The reason to use location services that the user sees. */
@property(copy, nonatomic) NSString *purpose AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
/* The minimum distance between two updates. */
@property(assign _RETRO_CL_NONATOMIC) CLLocationDistance distanceFilter;
/* The accuracy that the manager tries to get. */
@property(assign _RETRO_CL_NONATOMIC) CLLocationAccuracy desiredAccuracy;
/* The last location, or nil. */
@property(readonly _RETRO_CL_NONATOMIC) CLLocation *location;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The old instance form of +headingAvailable. */
@property(readonly, nonatomic) BOOL headingAvailable AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The minimum change of the heading between two updates, in degrees. */
@property(assign, nonatomic) CLLocationDegrees headingFilter AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The orientation of the device for the heading. */
@property(assign, nonatomic) CLDeviceOrientation headingOrientation AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The last heading, or nil. */
@property(readonly, nonatomic) CLHeading *heading AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The largest radius of a monitored region, and the monitored regions. */
@property(readonly, nonatomic) CLLocationDistance maximumRegionMonitoringDistance
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
@property(readonly, nonatomic) NSSet *monitoredRegions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
/* Start and stop the location updates. */
- (void)startUpdatingLocation;
- (void)stopUpdatingLocation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Start and stop the heading updates. */
- (void)startUpdatingHeading AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)stopUpdatingHeading AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Remove the heading calibration display. */
- (void)dismissHeadingCalibrationDisplay AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Start and stop the updates on significant changes of the location. */
- (void)startMonitoringSignificantLocationChanges AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)stopMonitoringSignificantLocationChanges AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Start and stop the monitoring of the region REGION. */
- (void)startMonitoringForRegion:(CLRegion *)region desiredAccuracy:(CLLocationAccuracy)accuracy
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)stopMonitoringForRegion:(CLRegion *)region AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
@end

/* The messages that the delegate of a location manager gets. */
@protocol CLLocationManagerDelegate <NSObject>
@optional
/* The location changed from OLDLOCATION to NEWLOCATION. */
- (void)locationManager:(CLLocationManager *)manager didUpdateToLocation:(CLLocation *)newLocation
           fromLocation:(CLLocation *)oldLocation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The heading changed. */
- (void)locationManager:(CLLocationManager *)manager didUpdateHeading:(CLHeading *)newHeading;
/* Tell if the manager can show the heading calibration display. */
- (BOOL)locationManagerShouldDisplayHeadingCalibration:(CLLocationManager *)manager;
/* The computer went into, or out of, the region REGION. */
- (void)locationManager:(CLLocationManager *)manager didEnterRegion:(CLRegion *)region;
- (void)locationManager:(CLLocationManager *)manager didExitRegion:(CLRegion *)region;
#endif
/* The manager could not get the location. */
- (void)locationManager:(CLLocationManager *)manager didFailWithError:(NSError *)error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The monitoring of the region REGION failed. */
- (void)locationManager:(CLLocationManager *)manager monitoringDidFailForRegion:(CLRegion *)region
              withError:(NSError *)error;
/* The authorization of the application changed. */
- (void)locationManager:(CLLocationManager *)manager didChangeAuthorizationStatus:(CLAuthorizationStatus)status;
#endif
@end

#undef _RETRO_CL_NONATOMIC
