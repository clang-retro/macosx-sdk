/*
 * MKGeometry.h: the coordinates, regions and map points of MapKit. A
 * map point is a position on the Mercator projection of the Earth.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#ifndef MKGeometry_h
#define MKGeometry_h

#import <MapKit/MKFoundation.h>

/* The size of a region, in degrees. */
typedef struct {
	CLLocationDegrees latitudeDelta;
	CLLocationDegrees longitudeDelta;
} MKCoordinateSpan;

/* A region: its center and its size. */
typedef struct {
	CLLocationCoordinate2D center;
	MKCoordinateSpan span;
} MKCoordinateRegion;

/* A point on the projected map. */
typedef struct {
	double x;
	double y;
} MKMapPoint;

/* A size on the projected map. */
typedef struct {
	double width;
	double height;
} MKMapSize;

/* A rectangle on the projected map. */
typedef struct {
	MKMapPoint origin;
	MKMapSize size;
} MKMapRect;

/* The scale of a zoom: screen points per map point. */
typedef CGFloat MKZoomScale;

/* Return a span. */
static inline MKCoordinateSpan MKCoordinateSpanMake(CLLocationDegrees latitudeDelta,
	CLLocationDegrees longitudeDelta)
{
	MKCoordinateSpan span;
	span.latitudeDelta = latitudeDelta;
	span.longitudeDelta = longitudeDelta;
	return span;
}

/* Return a region. */
static inline MKCoordinateRegion MKCoordinateRegionMake(CLLocationCoordinate2D centerCoordinate,
	MKCoordinateSpan span)
{
	MKCoordinateRegion region;
	region.center = centerCoordinate;
	region.span = span;
	return region;
}

/* Return a region with the size of a distance, in meters. */
MK_EXTERN MKCoordinateRegion MKCoordinateRegionMakeWithDistance(CLLocationCoordinate2D centerCoordinate,
	CLLocationDistance latitudinalMeters, CLLocationDistance longitudinalMeters);

/* The size and the rectangle of the whole world, and an empty rectangle. */
MK_EXTERN const MKMapSize MKMapSizeWorld;
MK_EXTERN const MKMapRect MKMapRectWorld;
MK_EXTERN const MKMapRect MKMapRectNull;

/* Convert between coordinates and map points. */
MK_EXTERN MKMapPoint MKMapPointForCoordinate(CLLocationCoordinate2D coordinate);
MK_EXTERN CLLocationCoordinate2D MKCoordinateForMapPoint(MKMapPoint mapPoint);

/* Convert between meters and map points at a latitude. */
MK_EXTERN CLLocationDistance MKMetersPerMapPointAtLatitude(CLLocationDegrees latitude);
MK_EXTERN double MKMapPointsPerMeterAtLatitude(CLLocationDegrees latitude);
MK_EXTERN CLLocationDistance MKMetersBetweenMapPoints(MKMapPoint a, MKMapPoint b);

/* Return the point, size and rectangle of the values. */
static inline MKMapPoint MKMapPointMake(double x, double y)
{
	MKMapPoint p = { x, y };
	return p;
}

static inline MKMapSize MKMapSizeMake(double width, double height)
{
	MKMapSize s = { width, height };
	return s;
}

static inline MKMapRect MKMapRectMake(double x, double y, double width, double height)
{
	MKMapRect r = { { x, y }, { width, height } };
	return r;
}

/* The edges, the centers and the size of a rectangle. */
static inline double MKMapRectGetMinX(MKMapRect rect) { return rect.origin.x; }
static inline double MKMapRectGetMinY(MKMapRect rect) { return rect.origin.y; }
static inline double MKMapRectGetMidX(MKMapRect rect) { return rect.origin.x + rect.size.width / 2.0; }
static inline double MKMapRectGetMidY(MKMapRect rect) { return rect.origin.y + rect.size.height / 2.0; }
static inline double MKMapRectGetMaxX(MKMapRect rect) { return rect.origin.x + rect.size.width; }
static inline double MKMapRectGetMaxY(MKMapRect rect) { return rect.origin.y + rect.size.height; }
static inline double MKMapRectGetWidth(MKMapRect rect) { return rect.size.width; }
static inline double MKMapRectGetHeight(MKMapRect rect) { return rect.size.height; }

/* Compare points, sizes and rectangles. */
static inline BOOL MKMapPointEqualToPoint(MKMapPoint a, MKMapPoint b)
{
	return a.x == b.x && a.y == b.y;
}

static inline BOOL MKMapSizeEqualToSize(MKMapSize a, MKMapSize b)
{
	return a.width == b.width && a.height == b.height;
}

static inline BOOL MKMapRectEqualToRect(MKMapRect a, MKMapRect b)
{
	return MKMapPointEqualToPoint(a.origin, b.origin) && MKMapSizeEqualToSize(a.size, b.size);
}

static inline BOOL MKMapRectIsNull(MKMapRect rect)
{
	return __builtin_isinf(rect.origin.x) || __builtin_isinf(rect.origin.y);
}

static inline BOOL MKMapRectIsEmpty(MKMapRect rect)
{
	return MKMapRectIsNull(rect) || (rect.size.width == 0.0 && rect.size.height == 0.0);
}

/* The operations on rectangles. */
MK_EXTERN MKMapRect MKMapRectUnion(MKMapRect rect1, MKMapRect rect2);
MK_EXTERN MKMapRect MKMapRectIntersection(MKMapRect rect1, MKMapRect rect2);
MK_EXTERN MKMapRect MKMapRectInset(MKMapRect rect, double dx, double dy);
MK_EXTERN MKMapRect MKMapRectOffset(MKMapRect rect, double dx, double dy);
MK_EXTERN void MKMapRectDivide(MKMapRect rect, MKMapRect *slice, MKMapRect *remainder,
	double amount, CGRectEdge edge);
MK_EXTERN BOOL MKMapRectContainsPoint(MKMapRect rect, MKMapPoint point);
MK_EXTERN BOOL MKMapRectContainsRect(MKMapRect rect1, MKMapRect rect2);
MK_EXTERN BOOL MKMapRectIntersectsRect(MKMapRect rect1, MKMapRect rect2);
MK_EXTERN MKCoordinateRegion MKCoordinateRegionForMapRect(MKMapRect rect);
MK_EXTERN BOOL MKMapRectSpans180thMeridian(MKMapRect rect);
MK_EXTERN MKMapRect MKMapRectRemainder(MKMapRect rect);

/* Wrap an MKCoordinateSpan, a coordinate or a map point in an NSValue. */
@interface NSValue (NSValueMapKitGeometryExtensions)
+ (NSValue *)valueWithMKCoordinate:(CLLocationCoordinate2D)coordinate;
+ (NSValue *)valueWithMKCoordinateSpan:(MKCoordinateSpan)span;
- (CLLocationCoordinate2D)MKCoordinateValue;
- (MKCoordinateSpan)MKCoordinateSpanValue;
@end

#endif
