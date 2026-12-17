/*
 * MTLDevice.h: a GPU and the methods that make Metal objects for it
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLDevice_h
#define MTLDevice_h

#import <Metal/MTLTypes.h>
#import <Metal/MTLResource.h>
#import <Metal/MTLTexture.h>
#import <Metal/MTLLibrary.h>
#import <Metal/MTLSampler.h>
#import <Metal/MTLDepthStencil.h>
#import <Metal/MTLPipeline.h>
#import <Metal/MTLCommandBuffer.h>
#include <dispatch/dispatch.h>

@protocol MTLDevice;

/* Returns the GPU that the system prefers, or nil when there is none
 * that Metal supports. The caller owns the result. */
MTL_EXTERN id <MTLDevice> MTLCreateSystemDefaultDevice(void);
/* Returns all the GPUs that Metal supports. The caller owns the array. */
MTL_EXTERN NSArray *MTLCopyAllDevices(void);

/* The notifications of the GPUs that the user connects or removes
 * (10.13 and later). */
typedef NSString *MTLDeviceNotificationName;
MTL_EXTERN MTLDeviceNotificationName const MTLDeviceWasAddedNotification;
MTL_EXTERN MTLDeviceNotificationName const MTLDeviceRemovalRequestedNotification;
MTL_EXTERN MTLDeviceNotificationName const MTLDeviceWasRemovedNotification;

/* The handler of an asynchronous compilation. */
typedef void (^MTLNewLibraryCompletionHandler)(id <MTLLibrary> library, NSError *error);
typedef void (^MTLNewRenderPipelineStateCompletionHandler)(id <MTLRenderPipelineState> renderPipelineState,
                                                           NSError *error);
typedef void (^MTLNewComputePipelineStateCompletionHandler)(id <MTLComputePipelineState> computePipelineState,
                                                            NSError *error);

/* A GPU. Use it to make all the other Metal objects. */
@protocol MTLDevice <NSObject>
@property (readonly) NSString *name;
/* The IORegistry identifier of the GPU (10.13 and later). */
@property (readonly) uint64_t registryID;
@property (readonly) MTLSize maxThreadsPerThreadgroup;
@property (readonly, getter=isLowPower) BOOL lowPower;
@property (readonly, getter=isHeadless) BOOL headless;
@property (readonly, getter=isRemovable) BOOL removable;
@property (readonly) uint64_t recommendedMaxWorkingSetSize;
@property (readonly, getter=isDepth24Stencil8PixelFormatSupported) BOOL depth24Stencil8PixelFormatSupported;
@property (readonly) NSUInteger maxThreadgroupMemoryLength;
@property (readonly) NSUInteger maxBufferLength;

- (id <MTLCommandQueue>)newCommandQueue;
- (id <MTLCommandQueue>)newCommandQueueWithMaxCommandBufferCount:(NSUInteger)maxCommandBufferCount;

- (id <MTLBuffer>)newBufferWithLength:(NSUInteger)length options:(MTLResourceOptions)options;
- (id <MTLBuffer>)newBufferWithBytes:(const void *)pointer length:(NSUInteger)length
                             options:(MTLResourceOptions)options;
- (id <MTLBuffer>)newBufferWithBytesNoCopy:(void *)pointer length:(NSUInteger)length
                                   options:(MTLResourceOptions)options
                               deallocator:(void (^)(void *pointer, NSUInteger length))deallocator;

- (id <MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor;
- (id <MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor
                                  iosurface:(IOSurfaceRef)iosurface plane:(NSUInteger)plane;
- (id <MTLSamplerState>)newSamplerStateWithDescriptor:(MTLSamplerDescriptor *)descriptor;
- (id <MTLDepthStencilState>)newDepthStencilStateWithDescriptor:(MTLDepthStencilDescriptor *)descriptor;

/* The library of the .metal files of the main bundle (default.metallib). */
- (id <MTLLibrary>)newDefaultLibrary;
- (id <MTLLibrary>)newDefaultLibraryWithBundle:(NSBundle *)bundle error:(NSError **)error;
- (id <MTLLibrary>)newLibraryWithFile:(NSString *)filepath error:(NSError **)error;
- (id <MTLLibrary>)newLibraryWithURL:(NSURL *)url error:(NSError **)error;
- (id <MTLLibrary>)newLibraryWithData:(dispatch_data_t)data error:(NSError **)error;
/* Compiles Metal shading language source at run time. */
- (id <MTLLibrary>)newLibraryWithSource:(NSString *)source options:(MTLCompileOptions *)options
                                  error:(NSError **)error;
- (void)newLibraryWithSource:(NSString *)source options:(MTLCompileOptions *)options
           completionHandler:(MTLNewLibraryCompletionHandler)completionHandler;

- (id <MTLRenderPipelineState>)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
                                                              error:(NSError **)error;
- (void)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
                           completionHandler:(MTLNewRenderPipelineStateCompletionHandler)completionHandler;
- (id <MTLComputePipelineState>)newComputePipelineStateWithFunction:(id <MTLFunction>)computeFunction
                                                              error:(NSError **)error;
- (void)newComputePipelineStateWithFunction:(id <MTLFunction>)computeFunction
                          completionHandler:(MTLNewComputePipelineStateCompletionHandler)completionHandler;

- (BOOL)supportsTextureSampleCount:(NSUInteger)sampleCount;
@end

#endif
