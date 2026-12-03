/*
 * CATransformLayer.h: a layer that keeps the 3D positions of its
 * sublayers and does not draw itself (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A layer for 3D hierarchies. Only its sublayers are drawn. */
@interface CATransformLayer : CALayer
@end

#endif
