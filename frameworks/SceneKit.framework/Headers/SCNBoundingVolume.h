/*
 * SCNBoundingVolume.h: the protocol of the objects that have bounds.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

/* An object that has a bounding box and a bounding sphere. */
@protocol SCNBoundingVolume <NSObject>
- (BOOL)getBoundingBoxMin:(SCNVector3 *)min max:(SCNVector3 *)max;
- (BOOL)getBoundingSphereCenter:(SCNVector3 *)center radius:(CGFloat *)radius;
@end
