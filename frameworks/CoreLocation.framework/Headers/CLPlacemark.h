/*
 * CLPlacemark.h: the address and the names of a place (Mac OS X 10.8
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class CLLocation, CLRegion;

@interface CLPlacemark : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_CLPlacemark_reserved[1];
}
- (id)initWithPlacemark:(CLPlacemark *)placemark;
- (CLLocation *)location;
- (CLRegion *)region;
- (NSDictionary *)addressDictionary;
- (NSString *)name;
- (NSString *)thoroughfare;
- (NSString *)subThoroughfare;
- (NSString *)locality;
- (NSString *)subLocality;
- (NSString *)administrativeArea;
- (NSString *)subAdministrativeArea;
- (NSString *)postalCode;
- (NSString *)ISOcountryCode;
- (NSString *)country;
- (NSString *)inlandWater;
- (NSString *)ocean;
- (NSArray *)areasOfInterest;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101300
/* The time zone of the place (10.13). */
- (NSTimeZone *)timeZone;
#endif
@end
#endif
