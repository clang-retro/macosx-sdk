/*
 * MKOverlayRenderer.h: the objects that draw overlays.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKOverlay.h>

@class MKCircle, MKPolygon, MKPolyline, MKTileOverlay;

@interface MKOverlayRenderer : NSObject
- (instancetype)initWithOverlay:(id <MKOverlay>)overlay;
@property (nonatomic, readonly) id <MKOverlay> overlay;
- (CGPoint)pointForMapPoint:(MKMapPoint)mapPoint;
- (MKMapPoint)mapPointForPoint:(CGPoint)point;
- (CGRect)rectForMapRect:(MKMapRect)mapRect;
- (MKMapRect)mapRectForRect:(CGRect)rect;
- (BOOL)canDrawMapRect:(MKMapRect)mapRect zoomScale:(MKZoomScale)zoomScale;
- (void)drawMapRect:(MKMapRect)mapRect zoomScale:(MKZoomScale)zoomScale inContext:(CGContextRef)context;
- (void)setNeedsDisplay;
- (void)setNeedsDisplayInMapRect:(MKMapRect)mapRect;
@property CGFloat alpha;
@property (readonly) CGFloat contentScaleFactor;
@end

/* A renderer that fills and strokes a path. */
@interface MKOverlayPathRenderer : MKOverlayRenderer
@property (retain) NSColor *fillColor;
@property (retain) NSColor *strokeColor;
@property CGFloat lineWidth;
@property CGLineJoin lineJoin;
@property CGLineCap lineCap;
@property CGFloat miterLimit;
@property CGFloat lineDashPhase;
@property (copy) NSArray *lineDashPattern;
- (void)createPath;
@property CGPathRef path;
- (void)invalidatePath;
@end

@interface MKPolylineRenderer : MKOverlayPathRenderer
- (instancetype)initWithPolyline:(MKPolyline *)polyline;
@property (nonatomic, readonly) MKPolyline *polyline;
@end

@interface MKPolygonRenderer : MKOverlayPathRenderer
- (instancetype)initWithPolygon:(MKPolygon *)polygon;
@property (nonatomic, readonly) MKPolygon *polygon;
@end

@interface MKCircleRenderer : MKOverlayPathRenderer
- (instancetype)initWithCircle:(MKCircle *)circle;
@property (nonatomic, readonly) MKCircle *circle;
@end

@interface MKTileOverlayRenderer : MKOverlayRenderer
- (instancetype)initWithTileOverlay:(MKTileOverlay *)overlay;
- (void)reloadData;
@end
