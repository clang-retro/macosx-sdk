/*
 * MKLocalSearch.h: search for places and points of interest by name.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKGeometry.h>

@class MKLocalSearchResponse;

@interface MKLocalSearchRequest : NSObject <NSCopying>
- (instancetype)init;
@property (nonatomic, copy) NSString *naturalLanguageQuery;
@property (nonatomic, assign) MKCoordinateRegion region;
@end

@interface MKLocalSearchResponse : NSObject
@property (nonatomic, readonly) NSArray *mapItems;
@property (nonatomic, readonly) MKCoordinateRegion boundingRegion;
@end

/* The block that gets the response or an error. */
typedef void (^MKLocalSearchCompletionHandler)(MKLocalSearchResponse *response, NSError *error);

@interface MKLocalSearch : NSObject
- (instancetype)initWithRequest:(MKLocalSearchRequest *)request;
- (void)startWithCompletionHandler:(MKLocalSearchCompletionHandler)completionHandler;
- (void)cancel;
@property (nonatomic, readonly, getter=isSearching) BOOL searching;
@end
