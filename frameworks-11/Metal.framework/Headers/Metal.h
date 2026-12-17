/*
 * Metal.h: the umbrella header of Metal, the GPU interface of macOS
 * 10.11 and later. This clean-room header set has the devices, the
 * resources, the libraries, the compute and render pipelines and the
 * command buffers and encoders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#import <Metal/MTLTypes.h>
#import <Metal/MTLPixelFormat.h>
#import <Metal/MTLResource.h>
#import <Metal/MTLTexture.h>
#import <Metal/MTLLibrary.h>
#import <Metal/MTLSampler.h>
#import <Metal/MTLDepthStencil.h>
#import <Metal/MTLVertexDescriptor.h>
#import <Metal/MTLRenderPass.h>
#import <Metal/MTLPipeline.h>
#import <Metal/MTLCommandEncoder.h>
#import <Metal/MTLCommandBuffer.h>
#import <Metal/MTLDevice.h>
