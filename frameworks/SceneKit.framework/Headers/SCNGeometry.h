/*
 * SCNGeometry.h: the geometries of the nodes and their data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>
#import <SceneKit/SCNBoundingVolume.h>

@class SCNMaterial, SCNGeometrySource, SCNGeometryElement;

/* The kinds of primitives of a geometry element. */
typedef enum {
	SCNGeometryPrimitiveTypeTriangles = 0,
	SCNGeometryPrimitiveTypeTriangleStrip = 1,
	SCNGeometryPrimitiveTypeLine = 2,
	SCNGeometryPrimitiveTypePoint = 3
} SCNGeometryPrimitiveType;

/* The semantics of a geometry source. */
SCN_EXTERN NSString *const SCNGeometrySourceSemanticVertex;
SCN_EXTERN NSString *const SCNGeometrySourceSemanticNormal;
SCN_EXTERN NSString *const SCNGeometrySourceSemanticColor;
SCN_EXTERN NSString *const SCNGeometrySourceSemanticTexcoord;

/* A shape that can be drawn: its sources, elements and materials. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNGeometry : NSObject <SCNAnimatable, SCNBoundingVolume, NSCopying>

+ (id)geometry;
+ (id)geometryWithSources:(NSArray *)sources elements:(NSArray *)elements;

@property(nonatomic, copy) NSString *name;
@property(nonatomic, copy) NSArray *materials;
@property(nonatomic, retain) SCNMaterial *firstMaterial;
@property(nonatomic, readonly) NSInteger geometryElementCount;

- (SCNMaterial *)materialWithName:(NSString *)name;
- (void)insertMaterial:(SCNMaterial *)material atIndex:(NSUInteger)index;
- (void)removeMaterialAtIndex:(NSUInteger)index;
- (void)replaceMaterialAtIndex:(NSUInteger)index withMaterial:(SCNMaterial *)material;
- (NSArray *)geometrySourcesForSemantic:(NSString *)semantic;
- (SCNGeometryElement *)geometryElementAtIndex:(NSInteger)elementIndex;

@end

/* The vertex data of a geometry for one semantic. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNGeometrySource : NSObject

+ (id)geometrySourceWithData:(NSData *)data semantic:(NSString *)semantic vectorCount:(NSInteger)vectorCount floatComponents:(BOOL)floatComponents componentsPerVector:(NSInteger)componentsPerVector bytesPerComponent:(NSInteger)bytesPerComponent dataOffset:(NSInteger)offset dataStride:(NSInteger)stride;
+ (id)geometrySourceWithVertices:(const SCNVector3 *)vertices count:(NSInteger)count;
+ (id)geometrySourceWithNormals:(const SCNVector3 *)normals count:(NSInteger)count;
+ (id)geometrySourceWithTextureCoordinates:(const CGPoint *)texcoord count:(NSInteger)count;

@property(nonatomic, readonly) NSData *data;
@property(nonatomic, readonly) NSString *semantic;
@property(nonatomic, readonly) NSInteger vectorCount;
@property(nonatomic, readonly) BOOL floatComponents;
@property(nonatomic, readonly) NSInteger componentsPerVector;
@property(nonatomic, readonly) NSInteger bytesPerComponent;
@property(nonatomic, readonly) NSInteger dataOffset;
@property(nonatomic, readonly) NSInteger dataStride;

@end

/* The primitives of a geometry: indices into its sources. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNGeometryElement : NSObject

+ (id)geometryElementWithData:(NSData *)data primitiveType:(SCNGeometryPrimitiveType)primitiveType primitiveCount:(NSInteger)primitiveCount bytesPerIndex:(NSInteger)bytesPerIndex;

@property(nonatomic, readonly) NSData *data;
@property(nonatomic, readonly) SCNGeometryPrimitiveType primitiveType;
@property(nonatomic, readonly) NSInteger primitiveCount;
@property(nonatomic, readonly) NSInteger bytesPerIndex;

@end
