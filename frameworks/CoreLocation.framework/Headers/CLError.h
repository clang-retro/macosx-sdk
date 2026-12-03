/*
 * CLError.h: the error codes of Core Location.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <AvailabilityMacros.h>

/* The error codes of the domain kCLErrorDomain. */
typedef enum {
	kCLErrorLocationUnknown = 0,
	kCLErrorDenied,
	kCLErrorNetwork,
	kCLErrorHeadingFailure,
	kCLErrorRegionMonitoringDenied,
	kCLErrorRegionMonitoringFailure,
	kCLErrorRegionMonitoringSetupDelayed
} CLError;
