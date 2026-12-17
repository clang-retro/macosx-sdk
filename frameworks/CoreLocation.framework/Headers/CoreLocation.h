/*
 * CoreLocation.h: the umbrella header of Core Location (Mac OS X 10.6
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <CoreLocation/CLLocation.h>
#import <CoreLocation/CLLocationManager.h>
#import <CoreLocation/CLError.h>
#import <CoreLocation/CLErrorDomain.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <CoreLocation/CLHeading.h>
#import <CoreLocation/CLRegion.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
#import <CoreLocation/CLPlacemark.h>
#import <CoreLocation/CLGeocoder.h>
#endif
