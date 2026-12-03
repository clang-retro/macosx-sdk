/*
 * CAReplicatorLayer.h: a layer that draws copies of its sublayers
 * (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A layer that draws its sublayers more than one time, with a
   transform and a color change between the copies. */
@interface CAReplicatorLayer : CALayer
/* Get and set the number of copies. */
- (NSInteger)instanceCount;
- (void)setInstanceCount:(NSInteger)count;
/* Get and set whether the copies keep their depth. */
- (BOOL)preservesDepth;
- (void)setPreservesDepth:(BOOL)flag;
/* Get and set the delay between the copies, in seconds. */
- (CFTimeInterval)instanceDelay;
- (void)setInstanceDelay:(CFTimeInterval)delay;
/* Get and set the transform between the copies. */
- (CATransform3D)instanceTransform;
- (void)setInstanceTransform:(CATransform3D)transform;
/* Get and set the color of the first copy. */
- (CGColorRef)instanceColor;
- (void)setInstanceColor:(CGColorRef)color;
/* Get and set the color change between the copies. */
- (float)instanceRedOffset;
- (void)setInstanceRedOffset:(float)offset;
- (float)instanceGreenOffset;
- (void)setInstanceGreenOffset:(float)offset;
- (float)instanceBlueOffset;
- (void)setInstanceBlueOffset:(float)offset;
- (float)instanceAlphaOffset;
- (void)setInstanceAlphaOffset:(float)offset;
@end

#endif
