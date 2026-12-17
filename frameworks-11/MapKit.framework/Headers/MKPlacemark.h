/*
 * MKPlacemark.h: a placemark that is also a map annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKAnnotation.h>

@class CNPostalAddress;

@interface MKPlacemark : CLPlacemark <MKAnnotation>
- (instancetype)initWithCoordinate:(CLLocationCoordinate2D)coordinate;
- (instancetype)initWithCoordinate:(CLLocationCoordinate2D)coordinate
		addressDictionary:(NSDictionary *)addressDictionary;
- (instancetype)initWithCoordinate:(CLLocationCoordinate2D)coordinate
		postalAddress:(CNPostalAddress *)postalAddress;
@property (nonatomic, readonly) NSString *countryCode;
@end
