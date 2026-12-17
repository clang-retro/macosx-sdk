/*
 * MDLCamera.h: a camera of a scene, with a physical lens and sensor.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLObject.h>

/* The kind of projection of a camera. */
enum {
	MDLCameraProjectionPerspective = 0,
	MDLCameraProjectionOrthographic = 1
};
typedef NSUInteger MDLCameraProjection;

@interface MDLCamera : MDLObject
@property (nonatomic, readonly) matrix_float4x4 projectionMatrix;
@property (nonatomic, assign) MDLCameraProjection projection;
- (void)frameBoundingBox:(MDLAxisAlignedBoundingBox)boundingBox setNearAndFar:(BOOL)setNearAndFar;
- (void)lookAt:(vector_float3)focusPosition;
- (void)lookAt:(vector_float3)focusPosition from:(vector_float3)cameraPosition;
- (vector_float3)rayTo:(vector_int2)pixel forViewPort:(vector_int2)size;
@property (nonatomic, assign) float nearVisibilityDistance;
@property (nonatomic, assign) float farVisibilityDistance;
@property (nonatomic, assign) float worldToMetersConversionScale;
@property (nonatomic, assign) float focalLength;
@property (nonatomic, assign) float focusDistance;
@property (nonatomic, assign) float fieldOfView;
@property (nonatomic, assign) float fStop;
@property (nonatomic, assign) vector_float2 sensorAspect;
@property (nonatomic, assign) float sensorVerticalAperture;
@end
