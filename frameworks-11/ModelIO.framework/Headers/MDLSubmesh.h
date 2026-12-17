/*
 * MDLSubmesh.h: the index data and material of one part of a mesh.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>
#import <ModelIO/MDLMeshBuffer.h>

@class MDLMaterial;

@interface MDLSubmesh : NSObject <MDLNamed>
- (instancetype)initWithName:(NSString *)name indexBuffer:(id <MDLMeshBuffer>)indexBuffer
		indexCount:(NSUInteger)indexCount indexType:(MDLIndexBitDepth)indexType
		geometryType:(MDLGeometryType)geometryType material:(MDLMaterial *)material;
- (instancetype)initWithIndexBuffer:(id <MDLMeshBuffer>)indexBuffer
		indexCount:(NSUInteger)indexCount indexType:(MDLIndexBitDepth)indexType
		geometryType:(MDLGeometryType)geometryType material:(MDLMaterial *)material;
- (id <MDLMeshBuffer>)indexBufferAsIndexType:(MDLIndexBitDepth)indexType;
@property (nonatomic, readonly, retain) id <MDLMeshBuffer> indexBuffer;
@property (nonatomic, readonly) NSUInteger indexCount;
@property (nonatomic, readonly) MDLIndexBitDepth indexType;
@property (nonatomic, readonly) MDLGeometryType geometryType;
@property (nonatomic, retain) MDLMaterial *material;
@property (nonatomic, copy) NSString *name;
@end
