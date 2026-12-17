/*
 * MDLMeshBuffer.h: the buffers that keep the vertex and index data of
 * meshes, and the allocators that make them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>

@protocol MDLMeshBufferAllocator, MDLMeshBufferZone;

/* The kind of data in a mesh buffer. */
enum {
	MDLMeshBufferTypeVertex = 1,
	MDLMeshBufferTypeIndex = 2,
	MDLMeshBufferTypeCustom = 3
};
typedef NSUInteger MDLMeshBufferType;

/* The memory of a mesh buffer, mapped for the CPU. */
@interface MDLMeshBufferMap : NSObject
- (instancetype)initWithBytes:(void *)bytes deallocator:(void (^)(void))deallocator;
@property (nonatomic, readonly) void *bytes;
@end

/* A buffer of mesh data. */
@protocol MDLMeshBuffer <NSObject, NSCopying>
- (void)fillData:(NSData *)data offset:(NSUInteger)offset;
- (MDLMeshBufferMap *)map;
@property (nonatomic, readonly) NSUInteger length;
@property (nonatomic, readonly, retain) id <MDLMeshBufferAllocator> allocator;
@property (nonatomic, readonly, retain) id <MDLMeshBufferZone> zone;
@property (nonatomic, readonly) MDLMeshBufferType type;
@end

/* A part of memory from which an allocator makes buffers. */
@protocol MDLMeshBufferZone <NSObject>
@property (nonatomic, readonly) NSUInteger capacity;
@property (nonatomic, readonly) id <MDLMeshBufferAllocator> allocator;
@end

/* An object that makes mesh buffers. */
@protocol MDLMeshBufferAllocator <NSObject>
- (id <MDLMeshBufferZone>)newZone:(NSUInteger)capacity;
- (id <MDLMeshBufferZone>)newZoneForBuffersWithSize:(NSArray *)sizes andType:(NSArray *)types;
- (id <MDLMeshBuffer>)newBuffer:(NSUInteger)length type:(MDLMeshBufferType)type;
- (id <MDLMeshBuffer>)newBufferWithData:(NSData *)data type:(MDLMeshBufferType)type;
- (id <MDLMeshBuffer>)newBufferFromZone:(id <MDLMeshBufferZone>)zone length:(NSUInteger)length
		type:(MDLMeshBufferType)type;
- (id <MDLMeshBuffer>)newBufferFromZone:(id <MDLMeshBufferZone>)zone data:(NSData *)data
		type:(MDLMeshBufferType)type;
@end

/* A mesh buffer that keeps its data in an NSData object. */
@interface MDLMeshBufferData : NSObject <MDLMeshBuffer>
- (instancetype)initWithType:(MDLMeshBufferType)type length:(NSUInteger)length;
- (instancetype)initWithType:(MDLMeshBufferType)type data:(NSData *)data;
@property (nonatomic, readonly, retain) NSData *data;
@end

/* The allocator of MDLMeshBufferData objects. */
@interface MDLMeshBufferDataAllocator : NSObject <MDLMeshBufferAllocator>
@end

/* The default zone of an allocator. */
@interface MDLMeshBufferZoneDefault : NSObject <MDLMeshBufferZone>
@end
