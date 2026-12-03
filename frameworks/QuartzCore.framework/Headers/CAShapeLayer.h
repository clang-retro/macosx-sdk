/*
 * CAShapeLayer.h: a layer that draws a path (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A layer that fills and strokes a CGPath. */
@interface CAShapeLayer : CALayer
/* Get and set the path. */
- (CGPathRef)path;
- (void)setPath:(CGPathRef)path;
/* Get and set the fill color and the fill rule. */
- (CGColorRef)fillColor;
- (void)setFillColor:(CGColorRef)color;
- (NSString *)fillRule;
- (void)setFillRule:(NSString *)rule;
/* Get and set the stroke color. */
- (CGColorRef)strokeColor;
- (void)setStrokeColor:(CGColorRef)color;
/* Get and set the part of the path to stroke, from 0 to 1. */
- (CGFloat)strokeStart;
- (void)setStrokeStart:(CGFloat)value;
- (CGFloat)strokeEnd;
- (void)setStrokeEnd:(CGFloat)value;
/* Get and set the line width, the miter limit, the cap and the join. */
- (CGFloat)lineWidth;
- (void)setLineWidth:(CGFloat)width;
- (CGFloat)miterLimit;
- (void)setMiterLimit:(CGFloat)limit;
- (NSString *)lineCap;
- (void)setLineCap:(NSString *)cap;
- (NSString *)lineJoin;
- (void)setLineJoin:(NSString *)join;
/* Get and set the dash phase and the dash pattern (NSNumbers). */
- (CGFloat)lineDashPhase;
- (void)setLineDashPhase:(CGFloat)phase;
- (NSArray *)lineDashPattern;
- (void)setLineDashPattern:(NSArray *)pattern;
@end

/* The values of fillRule. */
CA_EXTERN NSString *const kCAFillRuleNonZero AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAFillRuleEvenOdd AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The values of lineJoin. */
CA_EXTERN NSString *const kCALineJoinMiter AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCALineJoinRound AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCALineJoinBevel AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The values of lineCap. */
CA_EXTERN NSString *const kCALineCapButt AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCALineCapRound AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCALineCapSquare AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif
