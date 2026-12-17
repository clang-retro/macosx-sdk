/*
 * MTLResource.h: the memory objects of Metal, buffers and textures
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLResource_h
#define MTLResource_h

#import <Metal/MTLTypes.h>
#import <Metal/MTLPixelFormat.h>

@protocol MTLDevice, MTLTexture;
@class MTLTextureDescriptor;

/* How the processor caches the memory of a resource. */
enum {
	MTLCPUCacheModeDefaultCache = 0,
	MTLCPUCacheModeWriteCombined = 1
};
typedef NSUInteger MTLCPUCacheMode;

/* Where the memory of a resource is: shared by the processor and the
 * GPU, in two copies that the program keeps the same (managed), or only
 * in the GPU (private). */
enum {
	MTLStorageModeShared = 0,
	MTLStorageModeManaged = 1,
	MTLStorageModePrivate = 2
};
typedef NSUInteger MTLStorageMode;

/* Whether the system can discard the contents of a resource. */
enum {
	MTLPurgeableStateKeepCurrent = 1,
	MTLPurgeableStateNonVolatile = 2,
	MTLPurgeableStateVolatile = 3,
	MTLPurgeableStateEmpty = 4
};
typedef NSUInteger MTLPurgeableState;

#define MTLResourceCPUCacheModeShift 0
#define MTLResourceStorageModeShift 4
#define MTLResourceHazardTrackingModeShift 8

/* The options of a new buffer: a cache mode and a storage mode. */
enum {
	MTLResourceCPUCacheModeDefaultCache = MTLCPUCacheModeDefaultCache << MTLResourceCPUCacheModeShift,
	MTLResourceCPUCacheModeWriteCombined = MTLCPUCacheModeWriteCombined << MTLResourceCPUCacheModeShift,
	MTLResourceStorageModeShared = MTLStorageModeShared << MTLResourceStorageModeShift,
	MTLResourceStorageModeManaged = MTLStorageModeManaged << MTLResourceStorageModeShift,
	MTLResourceStorageModePrivate = MTLStorageModePrivate << MTLResourceStorageModeShift,
	MTLResourceHazardTrackingModeUntracked = 1 << MTLResourceHazardTrackingModeShift,
	MTLResourceOptionCPUCacheModeDefault = MTLResourceCPUCacheModeDefaultCache,
	MTLResourceOptionCPUCacheModeWriteCombined = MTLResourceCPUCacheModeWriteCombined
};
typedef NSUInteger MTLResourceOptions;

/* The properties that all resources have. */
@protocol MTLResource <NSObject>
@property (copy) NSString *label;
@property (readonly) id <MTLDevice> device;
@property (readonly) MTLCPUCacheMode cpuCacheMode;
@property (readonly) MTLStorageMode storageMode;
/* Sets the purgeable state; returns the state before the call. */
- (MTLPurgeableState)setPurgeableState:(MTLPurgeableState)state;
@end

/* Memory with no format, that shaders read and write. */
@protocol MTLBuffer <MTLResource>
@property (readonly) NSUInteger length;
/* The address of the contents. It is NULL for a private buffer. */
- (void *)contents;
/* Tells the GPU that the program changed a range of a managed buffer. */
- (void)didModifyRange:(NSRange)range;
- (id <MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor
                                     offset:(NSUInteger)offset
                                bytesPerRow:(NSUInteger)bytesPerRow;
@end

#endif
