/*
 * MDLAsset.h: a 3D asset: a set of objects that Model I/O reads from a
 * file or writes to a file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLObject.h>
#import <ModelIO/MDLMeshBuffer.h>
#import <ModelIO/MDLVertexDescriptor.h>

@interface MDLAsset : NSObject <NSCopying, NSFastEnumeration>

- (instancetype)initWithURL:(NSURL *)URL;
- (instancetype)initWithURL:(NSURL *)URL vertexDescriptor:(MDLVertexDescriptor *)vertexDescriptor
		bufferAllocator:(id <MDLMeshBufferAllocator>)bufferAllocator;
- (instancetype)initWithBufferAllocator:(id <MDLMeshBufferAllocator>)bufferAllocator;
- (instancetype)initWithURL:(NSURL *)URL vertexDescriptor:(MDLVertexDescriptor *)vertexDescriptor
		bufferAllocator:(id <MDLMeshBufferAllocator>)bufferAllocator
		preserveTopology:(BOOL)preserveTopology error:(NSError **)error;

- (BOOL)exportAssetToURL:(NSURL *)URL;
- (BOOL)exportAssetToURL:(NSURL *)URL error:(NSError **)error;

/* Tell if Model I/O can read or write a file with the extension. */
+ (BOOL)canImportFileExtension:(NSString *)extension;
+ (BOOL)canExportFileExtension:(NSString *)extension;

- (void)addObject:(MDLObject *)object;
- (void)removeObject:(MDLObject *)object;
- (MDLObject *)objectAtIndex:(NSUInteger)index;
- (MDLObject *)objectAtIndexedSubscript:(NSUInteger)index;
- (MDLObject *)objectAtPath:(NSString *)path;
- (NSArray *)childObjectsOfClass:(Class)objectClass;
- (void)loadTextures;
- (MDLAxisAlignedBoundingBox)boundingBoxAtTime:(NSTimeInterval)time;

@property (nonatomic, readonly) MDLAxisAlignedBoundingBox boundingBox;
@property (nonatomic, readonly) NSUInteger count;
@property (nonatomic, readonly, retain) NSURL *URL;
@property (nonatomic, readonly, retain) id <MDLMeshBufferAllocator> bufferAllocator;
@property (nonatomic, readonly, retain) MDLVertexDescriptor *vertexDescriptor;
@property (nonatomic, readwrite) NSTimeInterval frameInterval;
@property (nonatomic, readwrite) NSTimeInterval startTime;
@property (nonatomic, readwrite) NSTimeInterval endTime;
@property (nonatomic, readwrite) vector_float3 upAxis;

@end
