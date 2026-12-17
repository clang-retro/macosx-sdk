/*
 * CLGeocoder.h: convert between coordinates and addresses with a
 * network service (Mac OS X 10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class CLLocation, CLRegion;

/* The block that gets the placemarks (CLPlacemark) or an error. */
typedef void (^CLGeocodeCompletionHandler)(NSArray *placemarks, NSError *error);

@interface CLGeocoder : NSObject {
@private
	void *_retro_CLGeocoder_reserved[1];
}
@property (readonly, getter=isGeocoding) BOOL geocoding;
- (void)reverseGeocodeLocation:(CLLocation *)location
		completionHandler:(CLGeocodeCompletionHandler)completionHandler;
- (void)geocodeAddressDictionary:(NSDictionary *)addressDictionary
		completionHandler:(CLGeocodeCompletionHandler)completionHandler;
- (void)geocodeAddressString:(NSString *)addressString
		completionHandler:(CLGeocodeCompletionHandler)completionHandler;
- (void)geocodeAddressString:(NSString *)addressString inRegion:(CLRegion *)region
		completionHandler:(CLGeocodeCompletionHandler)completionHandler;
- (void)cancelGeocode;
@end
#endif
