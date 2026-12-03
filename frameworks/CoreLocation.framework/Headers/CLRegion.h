/*
 * CLRegion.h: a circular geographical region (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Location documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreLocation/CLLocation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A circular region. */
@interface CLRegion : NSObject <NSCopying, NSCoding>
/* Make a region with the center CENTER, the radius RADIUS (meters) and
 * the identifier IDENTIFIER. */
- (id)initCircularRegionWithCenter:(CLLocationCoordinate2D)center radius:(CLLocationDistance)radius
                        identifier:(NSString *)identifier;
/* The center, the radius and the identifier. */
@property(readonly, nonatomic) CLLocationCoordinate2D center;
@property(readonly, nonatomic) CLLocationDistance radius;
@property(readonly, nonatomic) NSString *identifier;
/* Tell if the region contains COORDINATE. */
- (BOOL)containsCoordinate:(CLLocationCoordinate2D)coordinate;
@end

#endif
