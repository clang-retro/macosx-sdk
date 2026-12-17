/*
 * MPSKernel.h: the base class of all kernels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#import <MetalPerformanceShaders/MPSCoreTypes.h>

/* The base class of all kernels. */
@interface MPSKernel : NSObject <NSCopying, NSSecureCoding>
@property MPSKernelOptions options;
@property (readonly, retain) id <MTLDevice> device;
@property (copy) NSString *label;
- (instancetype)initWithDevice:(id <MTLDevice>)device;
- (instancetype)copyWithZone:(NSZone *)zone device:(id <MTLDevice>)device;
- (instancetype)initWithCoder:(NSCoder *)aDecoder device:(id <MTLDevice>)device;
@end

/* Return YES if Metal Performance Shaders supports the device. */
MPS_EXPORT BOOL MPSSupportsMTLDevice(id <MTLDevice> device);

/* Return the preferred device for Metal Performance Shaders. */
MPS_EXPORT id <MTLDevice> MPSGetPreferredDevice(NSUInteger options);
