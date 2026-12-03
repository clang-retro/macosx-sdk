/*
 * CLLocationManager.h: the object that sends the location of the
 * computer to its delegate.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreLocation/CLLocation.h>

@class CLRegion;
@protocol CLLocationManagerDelegate;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The authorization of the application to use location services. */
typedef enum {
	kCLAuthorizationStatusNotDetermined = 0,
	kCLAuthorizationStatusRestricted,
	kCLAuthorizationStatusDenied,
	kCLAuthorizationStatusAuthorized
} CLAuthorizationStatus;
#endif

/* A location manager. */
@interface CLLocationManager : NSObject {
@private
	id _retro_CLLocationManager_reserved[1];
}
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
- (id<CLLocationManagerDelegate>)delegate;
- (void)setDelegate:(id<CLLocationManagerDelegate>)delegate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The reason to use location services that the user sees. */
- (NSString *)purpose AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)setPurpose:(NSString *)purpose AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
/* The minimum distance between two updates. */
- (CLLocationDistance)distanceFilter;
- (void)setDistanceFilter:(CLLocationDistance)distanceFilter;
/* The accuracy that the manager tries to get. */
- (CLLocationAccuracy)desiredAccuracy;
- (void)setDesiredAccuracy:(CLLocationAccuracy)desiredAccuracy;
/* The last location, or nil. */
- (CLLocation *)location;
/* Start and stop the location updates. */
- (void)startUpdatingLocation;
- (void)stopUpdatingLocation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Start and stop the updates on significant changes of the location. */
- (void)startMonitoringSignificantLocationChanges AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)stopMonitoringSignificantLocationChanges AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Start and stop the monitoring of the region REGION. */
- (void)startMonitoringForRegion:(CLRegion *)region desiredAccuracy:(CLLocationAccuracy)accuracy
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (void)stopMonitoringForRegion:(CLRegion *)region AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The largest radius of a monitored region, and the monitored regions. */
- (CLLocationDistance)maximumRegionMonitoringDistance AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
- (NSSet *)monitoredRegions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
@end

/* The messages that the delegate of a location manager gets. */
@protocol CLLocationManagerDelegate <NSObject>
@optional
/* The location changed from OLDLOCATION to NEWLOCATION. */
- (void)locationManager:(CLLocationManager *)manager didUpdateToLocation:(CLLocation *)newLocation
           fromLocation:(CLLocation *)oldLocation;
/* The manager could not get the location. */
- (void)locationManager:(CLLocationManager *)manager didFailWithError:(NSError *)error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The computer went into, or out of, the region REGION. */
- (void)locationManager:(CLLocationManager *)manager didEnterRegion:(CLRegion *)region;
- (void)locationManager:(CLLocationManager *)manager didExitRegion:(CLRegion *)region;
/* The monitoring of the region REGION failed. */
- (void)locationManager:(CLLocationManager *)manager monitoringDidFailForRegion:(CLRegion *)region
              withError:(NSError *)error;
/* The authorization of the application changed. */
- (void)locationManager:(CLLocationManager *)manager didChangeAuthorizationStatus:(CLAuthorizationStatus)status;
#endif
@end
