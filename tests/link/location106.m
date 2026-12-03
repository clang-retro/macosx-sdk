/*
 * location106.m: use Core Location and Service Management (Mac OS X
 * 10.6 and 10.7), so that the program links against their stubs.
 */
#import <CoreLocation/CoreLocation.h>
#include <ServiceManagement/ServiceManagement.h>

/* Make a location manager and read the launchd jobs. */
int main(void)
{
	CLLocationManager *manager = [[CLLocationManager alloc] init];
	CLLocation *here = [[CLLocation alloc] initWithLatitude:51.5 longitude:0.0];
	CFStringRef keys[] = {
		kSMDomainSystemLaunchd, kSMInfoKeyPrivilegedExecutables, kSMErrorDomainFramework
	};

	(void)keys;
	(void)kCLErrorDomain;
	[manager setDesiredAccuracy:kCLLocationAccuracyBest];
	[manager setDistanceFilter:kCLDistanceFilterNone];
	(void)[here distanceFromLocation:here];
	(void)[CLLocationManager locationServicesEnabled];
	(void)SMCopyAllJobDictionaries(kSMDomainUserLaunchd);
	(void)SMJobBless(kSMDomainSystemLaunchd, CFSTR("org.example.helper"), NULL, NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		CLRegion *region = [[CLRegion alloc] initCircularRegionWithCenter:
			CLLocationCoordinate2DMake(51.5, 0.0) radius:100.0 identifier:@"test"];

		(void)CLLocationCoordinate2DIsValid(kCLLocationCoordinate2DInvalid);
		(void)[CLHeading class];
		(void)kCLHeadingFilterNone;
		(void)kCLLocationAccuracyBestForNavigation;
		[region release];
		(void)SMLoginItemSetEnabled(CFSTR("org.example.login"), true);
	}
#endif
	[here release];
	[manager release];
	return 0;
}
