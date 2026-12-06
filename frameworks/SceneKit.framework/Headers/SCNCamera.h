/*
 * SCNCamera.h: a camera: a point of view of a scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>

/* A camera. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNCamera : NSObject <SCNAnimatable, NSCopying>

+ (SCNCamera *)camera;

@property(nonatomic, copy) NSString *name;
@property(nonatomic) double xFov;
@property(nonatomic) double yFov;
@property(nonatomic) double zNear;
@property(nonatomic) double zFar;
@property(nonatomic) BOOL usesOrthographicProjection;

- (SCNMatrix4)projectionTransform;
- (void)setProjectionTransform:(SCNMatrix4)projectionTransform;

@end
