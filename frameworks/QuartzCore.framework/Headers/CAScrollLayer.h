/*
 * CAScrollLayer.h: a layer that shows a part of its sublayers (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A scrolling layer. */
@interface CAScrollLayer : CALayer
- (void)scrollToPoint:(CGPoint)p;
- (void)scrollToRect:(CGRect)r;
- (NSString *)scrollMode;
- (void)setScrollMode:(NSString *)mode;
@end

/* The values of scrollMode. */
CA_EXTERN NSString *const kCAScrollNone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAScrollVertically AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAScrollHorizontally AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAScrollBoth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif
