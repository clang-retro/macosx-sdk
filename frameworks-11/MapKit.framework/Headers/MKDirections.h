/*
 * MKDirections.h: get routes and travel times between two places.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKTypes.h>

@class MKMapItem, MKPolyline;

@interface MKDirectionsRequest : NSObject
- (MKMapItem *)source;
- (void)setSource:(MKMapItem *)source;
- (MKMapItem *)destination;
- (void)setDestination:(MKMapItem *)destination;
@property (nonatomic) MKDirectionsTransportType transportType;
@property (nonatomic) BOOL requestsAlternateRoutes;
@property (nonatomic, copy) NSDate *departureDate;
@property (nonatomic, copy) NSDate *arrivalDate;
@end

/* One step of a route. */
@interface MKRouteStep : NSObject
@property (nonatomic, readonly) NSString *instructions;
@property (nonatomic, readonly) NSString *notice;
@property (nonatomic, readonly) MKPolyline *polyline;
@property (nonatomic, readonly) CLLocationDistance distance;
@property (nonatomic, readonly) MKDirectionsTransportType transportType;
@end

@interface MKRoute : NSObject
@property (nonatomic, readonly) NSString *name;
@property (nonatomic, readonly) NSArray *advisoryNotices;
@property (nonatomic, readonly) CLLocationDistance distance;
@property (nonatomic, readonly) NSTimeInterval expectedTravelTime;
@property (nonatomic, readonly) MKDirectionsTransportType transportType;
@property (nonatomic, readonly) MKPolyline *polyline;
@property (nonatomic, readonly) NSArray *steps;
@end

@interface MKDirectionsResponse : NSObject
@property (nonatomic, readonly) MKMapItem *source;
@property (nonatomic, readonly) MKMapItem *destination;
@property (nonatomic, readonly) NSArray *routes;
@end

@interface MKETAResponse : NSObject
@property (nonatomic, readonly) MKMapItem *source;
@property (nonatomic, readonly) MKMapItem *destination;
@property (nonatomic, readonly) NSTimeInterval expectedTravelTime;
@property (nonatomic, readonly) CLLocationDistance distance;
@property (nonatomic, readonly) NSDate *expectedArrivalDate;
@property (nonatomic, readonly) NSDate *expectedDepartureDate;
@property (nonatomic, readonly) MKDirectionsTransportType transportType;
@end

typedef void (^MKDirectionsHandler)(MKDirectionsResponse *response, NSError *error);
typedef void (^MKETAHandler)(MKETAResponse *response, NSError *error);

@interface MKDirections : NSObject
- (instancetype)initWithRequest:(MKDirectionsRequest *)request;
- (void)calculateDirectionsWithCompletionHandler:(MKDirectionsHandler)completionHandler;
- (void)calculateETAWithCompletionHandler:(MKETAHandler)completionHandler;
- (void)cancel;
@property (nonatomic, readonly, getter=isCalculating) BOOL calculating;
@end
