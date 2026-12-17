/*
 * MDLMesh.h: a mesh: vertex buffers, a vertex descriptor and submeshes.
 * The class also makes the usual shapes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLObject.h>
#import <ModelIO/MDLMeshBuffer.h>
#import <ModelIO/MDLVertexDescriptor.h>

/* The data of one vertex attribute, mapped for the CPU. */
@interface MDLVertexAttributeData : NSObject
@property (nonatomic, retain) MDLMeshBufferMap *map;
@property (nonatomic) void *dataStart;
@property (nonatomic) NSUInteger stride;
@property (nonatomic) MDLVertexFormat format;
@property (nonatomic) NSUInteger bufferSize;
@end

@interface MDLMesh : MDLObject

- (instancetype)initWithBufferAllocator:(id <MDLMeshBufferAllocator>)bufferAllocator;
- (instancetype)initWithVertexBuffer:(id <MDLMeshBuffer>)vertexBuffer
		vertexCount:(NSUInteger)vertexCount descriptor:(MDLVertexDescriptor *)descriptor
		submeshes:(NSArray *)submeshes;
- (instancetype)initWithVertexBuffers:(NSArray *)vertexBuffers
		vertexCount:(NSUInteger)vertexCount descriptor:(MDLVertexDescriptor *)descriptor
		submeshes:(NSArray *)submeshes;

/* The usual shapes (10.12 and later). */
- (instancetype)initBoxWithExtent:(vector_float3)extent segments:(vector_uint3)segments
		inwardNormals:(BOOL)inwardNormals geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;
- (instancetype)initSphereWithExtent:(vector_float3)extent segments:(vector_uint2)segments
		inwardNormals:(BOOL)inwardNormals geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;
- (instancetype)initHemisphereWithExtent:(vector_float3)extent segments:(vector_uint2)segments
		inwardNormals:(BOOL)inwardNormals cap:(BOOL)cap
		geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;
- (instancetype)initCylinderWithExtent:(vector_float3)extent segments:(vector_uint2)segments
		inwardNormals:(BOOL)inwardNormals topCap:(BOOL)topCap bottomCap:(BOOL)bottomCap
		geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;
- (instancetype)initPlaneWithExtent:(vector_float3)extent segments:(vector_uint2)segments
		geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;
- (instancetype)initIcosahedronWithExtent:(vector_float3)extent inwardNormals:(BOOL)inwardNormals
		geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;

/* The usual shapes (10.11 and later). */
+ (MDLMesh *)newBoxWithDimensions:(vector_float3)dimensions segments:(vector_uint3)segments
		geometryType:(MDLGeometryType)geometryType inwardNormals:(BOOL)inwardNormals
		allocator:(id <MDLMeshBufferAllocator>)allocator;
+ (MDLMesh *)newEllipsoidWithRadii:(vector_float3)radii radialSegments:(NSUInteger)radialSegments
		verticalSegments:(NSUInteger)verticalSegments geometryType:(MDLGeometryType)geometryType
		inwardNormals:(BOOL)inwardNormals hemisphere:(BOOL)hemisphere
		allocator:(id <MDLMeshBufferAllocator>)allocator;
+ (MDLMesh *)newPlaneWithDimensions:(vector_float2)dimensions segments:(vector_uint2)segments
		geometryType:(MDLGeometryType)geometryType
		allocator:(id <MDLMeshBufferAllocator>)allocator;

- (MDLVertexAttributeData *)vertexAttributeDataForAttributeNamed:(NSString *)name;
- (MDLVertexAttributeData *)vertexAttributeDataForAttributeNamed:(NSString *)name
		asFormat:(MDLVertexFormat)format;
- (void)addAttributeWithName:(NSString *)name format:(MDLVertexFormat)format;
- (void)addNormalsWithAttributeNamed:(NSString *)attributeName creaseThreshold:(float)creaseThreshold;
- (void)addTangentBasisForTextureCoordinateAttributeNamed:(NSString *)textureCoordinateAttributeName
		tangentAttributeNamed:(NSString *)tangentAttributeName
		bitangentAttributeNamed:(NSString *)bitangentAttributeName;
- (BOOL)makeVerticesUniqueAndReturnError:(NSError **)error;

@property (nonatomic, readonly) MDLAxisAlignedBoundingBox boundingBox;
@property (nonatomic, copy) MDLVertexDescriptor *vertexDescriptor;
@property (nonatomic) NSUInteger vertexCount;
@property (nonatomic, retain) NSArray *vertexBuffers;
@property (nonatomic, copy) NSMutableArray *submeshes;
@property (nonatomic, readonly, retain) id <MDLMeshBufferAllocator> allocator;

@end
