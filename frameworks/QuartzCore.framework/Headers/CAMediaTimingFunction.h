/*
 * CAMediaTimingFunction.h: the pacing curves of animations (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CABase.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A cubic Bezier curve from (0, 0) to (1, 1) that maps the time of an
 * animation to its progress. */
@interface CAMediaTimingFunction : NSObject <NSCoding> {
@private
	struct CAMediaTimingFunctionPrivate *_priv;
}
+ (id)functionWithName:(NSString *)name;
+ (id)functionWithControlPoints:(float)c1x :(float)c1y :(float)c2x :(float)c2y;
- (id)initWithControlPoints:(float)c1x :(float)c1y :(float)c2x :(float)c2y;
/* Write control point IDX (0 to 3) to PTR[0] and PTR[1]. */
- (void)getControlPointAtIndex:(size_t)idx values:(float[2])ptr;
@end

/* The names of the usual timing functions. */
CA_EXTERN NSString *const kCAMediaTimingFunctionLinear AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAMediaTimingFunctionEaseIn AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAMediaTimingFunctionEaseOut AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAMediaTimingFunctionEaseInEaseOut AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The timing function of the implicit animations (10.6). */
CA_EXTERN NSString *const kCAMediaTimingFunctionDefault AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
