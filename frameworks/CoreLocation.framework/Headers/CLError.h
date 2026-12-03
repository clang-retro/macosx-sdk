/*
 * CLError.h: the error codes of Core Location.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The error codes of the domain kCLErrorDomain. */
typedef enum {
	kCLErrorLocationUnknown = 0,
	kCLErrorDenied,
	kCLErrorNetwork,
	kCLErrorHeadingFailure,
	kCLErrorRegionMonitoringDenied,
	kCLErrorRegionMonitoringFailure,
	kCLErrorRegionMonitoringSetupDelayed,
	kCLErrorGeocodeFoundNoResult,
	kCLErrorGeocodeCanceled
} CLError;
#else
/* The error codes of the domain kCLErrorDomain (Mac OS X 10.6). */
enum {
	kCLErrorLocationUnknown = 0,
	kCLErrorDenied
};
#endif
