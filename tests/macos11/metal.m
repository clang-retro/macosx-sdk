/*
 * metal.m: use the clean-room Metal headers of the macOS 11 sysroot.
 * The program compiles a compute kernel at run time, doubles an array
 * on the GPU, and makes a render pass for a CAMetalLayer. It also
 * multiplies two matrices with Metal Performance Shaders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>
#include <stdio.h>

static NSString *const kSource =
    @"#include <metal_stdlib>\n"
     "using namespace metal;\n"
     "kernel void twice(device float *v [[buffer(0)]], uint i [[thread_position_in_grid]])\n"
     "{ v[i] = v[i] * 2.0; }\n";

/* Double COUNT floats on DEVICE; return 0 when the results are correct. */
static int run_kernel(id <MTLDevice> device, NSUInteger count)
{
	NSError *error = nil;
	MTLCompileOptions *options = [MTLCompileOptions new];
	options.languageVersion = MTLLanguageVersion2_0;
	id <MTLLibrary> library = [device newLibraryWithSource:kSource options:options error:&error];
	id <MTLFunction> fn = [library newFunctionWithName:@"twice"];
	id <MTLComputePipelineState> pipeline = [device newComputePipelineStateWithFunction:fn error:&error];
	if (pipeline == nil) {
		printf("pipeline: %s\n", [[error description] UTF8String]);
		return 1;
	}
	id <MTLBuffer> buffer = [device newBufferWithLength:count * sizeof(float)
	                                            options:MTLResourceStorageModeShared];
	float *v = (float *)[buffer contents];
	for (NSUInteger i = 0; i < count; i++)
		v[i] = (float)i;

	id <MTLCommandQueue> queue = [device newCommandQueue];
	id <MTLCommandBuffer> cb = [queue commandBuffer];
	id <MTLComputeCommandEncoder> enc = [cb computeCommandEncoder];
	[enc setComputePipelineState:pipeline];
	[enc setBuffer:buffer offset:0 atIndex:0];
	NSUInteger width = pipeline.threadExecutionWidth;
	[enc dispatchThreads:MTLSizeMake(count, 1, 1) threadsPerThreadgroup:MTLSizeMake(width, 1, 1)];
	[enc endEncoding];
	[cb commit];
	[cb waitUntilCompleted];
	for (NSUInteger i = 0; i < count; i++)
		if (v[i] != 2.0f * (float)i)
			return 1;
	return cb.status == MTLCommandBufferStatusCompleted ? 0 : 1;
}

/* Make a render pass that clears the next drawable of LAYER. */
static MTLRenderPassDescriptor *clear_pass(CAMetalLayer *layer)
{
	id <CAMetalDrawable> drawable = [layer nextDrawable];
	MTLRenderPassDescriptor *pass = [MTLRenderPassDescriptor renderPassDescriptor];
	pass.colorAttachments[0].texture = drawable.texture;
	pass.colorAttachments[0].loadAction = MTLLoadActionClear;
	pass.colorAttachments[0].storeAction = MTLStoreActionStore;
	pass.colorAttachments[0].clearColor = MTLClearColorMake(0.1, 0.2, 0.3, 1.0);
	return pass;
}

/* Multiply two 4 x 4 matrices on the GPU. Return 0 on success. */
static int multiply(id <MTLDevice> device)
{
	if (!MPSSupportsMTLDevice(device))
		return 0;
	NSUInteger rowBytes = [MPSMatrixDescriptor rowBytesForColumns:4 dataType:MPSDataTypeFloat32];
	MPSMatrixDescriptor *desc = [MPSMatrixDescriptor matrixDescriptorWithRows:4 columns:4
	    rowBytes:rowBytes dataType:MPSDataTypeFloat32];
	MPSMatrix *a = [[MPSMatrix alloc] initWithDevice:device descriptor:desc];
	MPSMatrix *b = [[MPSMatrix alloc] initWithDevice:device descriptor:desc];
	MPSMatrix *c = [[MPSMatrix alloc] initWithDevice:device descriptor:desc];
	MPSMatrixMultiplication *mul = [[MPSMatrixMultiplication alloc] initWithDevice:device
	    resultRows:4 resultColumns:4 interiorColumns:4];
	id <MTLCommandBuffer> cb = [[device newCommandQueue] commandBuffer];
	[mul encodeToCommandBuffer:cb leftMatrix:a rightMatrix:b resultMatrix:c];
	[cb commit];
	[cb waitUntilCompleted];
	return cb.status == MTLCommandBufferStatusCompleted ? 0 : 1;
}

/* Run the kernel and make the render pass. */
int main(void)
{
	@autoreleasepool {
		id <MTLDevice> device = MTLCreateSystemDefaultDevice();
		if (device == nil) {
			printf("no Metal device\n");
			return 0;
		}
		printf("%s\n", [device.name UTF8String]);
		CAMetalLayer *layer = [CAMetalLayer layer];
		layer.device = device;
		layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
		layer.drawableSize = CGSizeMake(64, 64);
		MTLRenderPassDescriptor *pass = clear_pass(layer);
		(void)pass;
		return run_kernel(device, 1024) | multiply(device);
	}
}
