/*
 * IKFilterUI.h: the views that Image Kit makes for the inputs of Core
 * Image filters.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>

@class IKFilterUIView;

/* The keys of the configuration of a filter view. */
extern NSString * const IKUISizeFlavor;
extern NSString * const IKUISizeMini;
extern NSString * const IKUISizeSmall;
extern NSString * const IKUISizeRegular;
extern NSString * const IKUImaxSize;
extern NSString * const IKUIFlavorAllowFallback;

@interface CIFilter (IKFilterUIAddition)
/* Return a view for the inputs of the filter, without the inputs in
   excludedKeys. */
- (IKFilterUIView *)viewForUIConfiguration:(NSDictionary *)inUIConfiguration
    excludedKeys:(NSArray *)inKeys;
@end

/* A filter that makes its own view. */
@protocol IKFilterCustomUIProvider
- (IKFilterUIView *)provideViewForUIConfiguration:(NSDictionary *)inUIConfiguration
    excludedKeys:(NSArray *)inKeys;
@end
