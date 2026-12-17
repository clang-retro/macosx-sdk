/*
 * MKShape.h: the shapes of annotations and overlays: points, lines,
 * polygons and circles.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKOverlay.h>

@interface MKShape : NSObject <MKAnnotation>
@property (nonatomic, copy) NSString *title;
@property (nonatomic, copy) NSString *subtitle;
@end

/* An annotation at a point. */
@interface MKPointAnnotation : MKShape
@property (nonatomic, assign) CLLocationCoordinate2D coordinate;
@end

/* A shape made of map points. */
@interface MKMultiPoint : MKShape
- (MKMapPoint *)points;
@property (nonatomic, readonly) NSUInteger pointCount;
- (void)getCoordinates:(CLLocationCoordinate2D *)coords range:(NSRange)range;
@end

/* A line through points. */
@interface MKPolyline : MKMultiPoint <MKOverlay>
+ (instancetype)polylineWithPoints:(const MKMapPoint *)points count:(NSUInteger)count;
+ (instancetype)polylineWithCoordinates:(const CLLocationCoordinate2D *)coords count:(NSUInteger)count;
@end

/* A polygon, with polygons that are holes in it. */
@interface MKPolygon : MKMultiPoint <MKOverlay>
+ (instancetype)polygonWithPoints:(const MKMapPoint *)points count:(NSUInteger)count;
+ (instancetype)polygonWithPoints:(const MKMapPoint *)points count:(NSUInteger)count
		interiorPolygons:(NSArray *)interiorPolygons;
+ (instancetype)polygonWithCoordinates:(const CLLocationCoordinate2D *)coords count:(NSUInteger)count;
+ (instancetype)polygonWithCoordinates:(const CLLocationCoordinate2D *)coords count:(NSUInteger)count
		interiorPolygons:(NSArray *)interiorPolygons;
@property (readonly) NSArray *interiorPolygons;
@end

/* A circle with a radius in meters. */
@interface MKCircle : MKShape <MKOverlay>
+ (instancetype)circleWithCenterCoordinate:(CLLocationCoordinate2D)coord radius:(CLLocationDistance)radius;
+ (instancetype)circleWithMapRect:(MKMapRect)mapRect;
@property (nonatomic, readonly) CLLocationDistance radius;
@end

/* A line along the shortest path on the surface of the Earth. */
@interface MKGeodesicPolyline : MKPolyline
@end

/* An overlay of map tiles from a URL template. */
@interface MKTileOverlay : NSObject <MKOverlay>
- (instancetype)initWithURLTemplate:(NSString *)URLTemplate;
@property CGSize tileSize;
@property (getter=isGeometryFlipped) BOOL geometryFlipped;
@property NSInteger minimumZ;
@property NSInteger maximumZ;
@property (readonly) NSString *URLTemplate;
@property BOOL canReplaceMapContent;
@end
