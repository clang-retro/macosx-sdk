/*
 * MKMapItem.h: a place on the map, and the launch of the Maps app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKFoundation.h>

@class MKPlacemark;

@interface MKMapItem : NSObject
@property (nonatomic, readonly) MKPlacemark *placemark;
@property (nonatomic, readonly) BOOL isCurrentLocation;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, copy) NSString *phoneNumber;
@property (nonatomic, retain) NSURL *url;
@property (nonatomic, copy) NSTimeZone *timeZone;
+ (MKMapItem *)mapItemForCurrentLocation;
- (instancetype)initWithPlacemark:(MKPlacemark *)placemark;
- (BOOL)openInMapsWithLaunchOptions:(NSDictionary *)launchOptions;
+ (BOOL)openMapsWithItems:(NSArray *)mapItems launchOptions:(NSDictionary *)launchOptions;
@end

/* The keys and values of the launch options. */
MK_EXTERN NSString * const MKLaunchOptionsDirectionsModeKey;
MK_EXTERN NSString * const MKLaunchOptionsMapTypeKey;
MK_EXTERN NSString * const MKLaunchOptionsShowsTrafficKey;
MK_EXTERN NSString * const MKLaunchOptionsDirectionsModeDefault;
MK_EXTERN NSString * const MKLaunchOptionsDirectionsModeDriving;
MK_EXTERN NSString * const MKLaunchOptionsDirectionsModeWalking;
MK_EXTERN NSString * const MKLaunchOptionsDirectionsModeTransit;
MK_EXTERN NSString * const MKLaunchOptionsMapCenterKey;
MK_EXTERN NSString * const MKLaunchOptionsMapSpanKey;
MK_EXTERN NSString * const MKLaunchOptionsCameraKey;
