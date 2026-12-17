/*
 * MDLTransform.h: the position, rotation and scale of an object.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>

/* A component that gives the local transform of an object. */
@protocol MDLTransformComponent <MDLComponent>
@property (nonatomic, assign) matrix_float4x4 matrix;
@property (nonatomic, assign) BOOL resetsTransform;
@property (nonatomic, readonly) NSTimeInterval minimumTime;
@property (nonatomic, readonly) NSTimeInterval maximumTime;
@property (nonatomic, readonly, copy) NSArray *keyTimes;
- (matrix_float4x4)localTransformAtTime:(NSTimeInterval)time;
@end

/* A transform made from a translation, a rotation, a shear and a scale. */
@interface MDLTransform : NSObject <MDLTransformComponent, NSCopying>
- (instancetype)init;
- (instancetype)initWithMatrix:(matrix_float4x4)matrix;
- (void)setIdentity;
@property (nonatomic, readwrite) vector_float3 translation;
@property (nonatomic, readwrite) vector_float3 rotation;
@property (nonatomic, readwrite) vector_float3 shear;
@property (nonatomic, readwrite) vector_float3 scale;
@end
