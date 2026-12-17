/*
 * MTKModel.h: Metal buffers and meshes for Model I/O assets
 * (10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MetalKit documentation.
 */
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <ModelIO/ModelIO.h>
#import <MetalKit/MTKDefines.h>

/* The error domain and the userInfo key of model errors. */
MTK_EXTERN NSString * const MTKModelErrorDomain;
MTK_EXTERN NSString * const MTKModelErrorKey;

/* An allocator of Metal buffers for Model I/O meshes. */
@interface MTKMeshBufferAllocator : NSObject <MDLMeshBufferAllocator>
- (instancetype)initWithDevice:(id <MTLDevice>)device;
@property (nonatomic, readonly) id <MTLDevice> device;
@end

/* A Model I/O mesh buffer that keeps its data in a Metal buffer. */
@interface MTKMeshBuffer : NSObject <MDLMeshBuffer>
@property (nonatomic, readonly) NSUInteger length;
@property (nonatomic, readonly) MTKMeshBufferAllocator *allocator;
@property (nonatomic, readonly) id <MDLMeshBufferZone> zone;
@property (nonatomic, readonly) MDLMeshBufferType type;
@property (nonatomic, readonly) id <MTLBuffer> buffer;
@property (nonatomic, readonly) NSUInteger offset;
@property (nonatomic, copy) NSString *name;
@end

/* The index data of one part of a mesh. */
@interface MTKSubmesh : NSObject
@property (nonatomic, readonly) MTLPrimitiveType primitiveType;
@property (nonatomic, readonly) MTLIndexType indexType;
@property (nonatomic, readonly) MTKMeshBuffer *indexBuffer;
@property (nonatomic, readonly) NSUInteger indexCount;
@property (nonatomic, copy) NSString *name;
@end

/* A mesh with its vertex buffers in Metal buffers. */
@interface MTKMesh : NSObject
- (instancetype)initWithMesh:(MDLMesh *)mesh device:(id <MTLDevice>)device
		error:(NSError **)error;
+ (NSArray *)newMeshesFromAsset:(MDLAsset *)asset device:(id <MTLDevice>)device
		sourceMeshes:(NSArray **)sourceMeshes error:(NSError **)error;
@property (nonatomic, readonly) NSArray *vertexBuffers;
@property (nonatomic, readonly) MDLVertexDescriptor *vertexDescriptor;
@property (nonatomic, readonly) NSArray *submeshes;
@property (nonatomic, readonly) NSUInteger vertexCount;
@property (nonatomic, copy) NSString *name;
@end

/* Convert a vertex descriptor between Model I/O and Metal. */
MTK_EXTERN MTLVertexDescriptor *MTKMetalVertexDescriptorFromModelIO(
	MDLVertexDescriptor *modelIODescriptor);
MTK_EXTERN MTLVertexDescriptor *MTKMetalVertexDescriptorFromModelIOWithError(
	MDLVertexDescriptor *modelIODescriptor, NSError **error);
MTK_EXTERN MDLVertexDescriptor *MTKModelIOVertexDescriptorFromMetal(
	MTLVertexDescriptor *metalDescriptor);
MTK_EXTERN MDLVertexDescriptor *MTKModelIOVertexDescriptorFromMetalWithError(
	MTLVertexDescriptor *metalDescriptor, NSError **error);

/* Convert a vertex format between Model I/O and Metal. */
MTK_EXTERN MDLVertexFormat MTKModelIOVertexFormatFromMetal(MTLVertexFormat vertexFormat);
MTK_EXTERN MTLVertexFormat MTKMetalVertexFormatFromModelIO(MDLVertexFormat vertexFormat);
