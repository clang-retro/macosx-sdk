/*
 * CAGradientLayer.h: a layer that draws a color gradient (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A layer that fills its bounds with a gradient. */
@interface CAGradientLayer : CALayer
/* Get and set the colors (CGColorRefs) of the gradient stops. */
- (NSArray *)colors;
- (void)setColors:(NSArray *)colors;
/* Get and set the locations (NSNumbers from 0 to 1) of the stops. */
- (NSArray *)locations;
- (void)setLocations:(NSArray *)locations;
/* Get and set the start point and the end point, in the unit square. */
- (CGPoint)startPoint;
- (void)setStartPoint:(CGPoint)point;
- (CGPoint)endPoint;
- (void)setEndPoint:(CGPoint)point;
/* Get and set the type of the gradient. */
- (NSString *)type;
- (void)setType:(NSString *)type;
@end

/* The value of type for a linear gradient. */
CA_EXTERN NSString *const kCAGradientLayerAxial AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif
