/*
 * MTLDepthStencil.h: the depth and stencil tests of a render pass
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLDepthStencil_h
#define MTLDepthStencil_h

#import <Metal/MTLTypes.h>

@protocol MTLDevice;

/* What a stencil test does with the stencil value. */
enum {
	MTLStencilOperationKeep = 0,
	MTLStencilOperationZero = 1,
	MTLStencilOperationReplace = 2,
	MTLStencilOperationIncrementClamp = 3,
	MTLStencilOperationDecrementClamp = 4,
	MTLStencilOperationInvert = 5,
	MTLStencilOperationIncrementWrap = 6,
	MTLStencilOperationDecrementWrap = 7
};
typedef NSUInteger MTLStencilOperation;

/* The stencil test of one face. */
@interface MTLStencilDescriptor : NSObject <NSCopying>
@property MTLCompareFunction stencilCompareFunction;
@property MTLStencilOperation stencilFailureOperation;
@property MTLStencilOperation depthFailureOperation;
@property MTLStencilOperation depthStencilPassOperation;
@property uint32_t readMask;
@property uint32_t writeMask;
@end

/* The properties of a new depth and stencil state. */
@interface MTLDepthStencilDescriptor : NSObject <NSCopying>
@property MTLCompareFunction depthCompareFunction;
@property (getter=isDepthWriteEnabled) BOOL depthWriteEnabled;
@property (copy) MTLStencilDescriptor *frontFaceStencil;
@property (copy) MTLStencilDescriptor *backFaceStencil;
@property (copy) NSString *label;
@end

/* A depth and stencil state that a render encoder uses. */
@protocol MTLDepthStencilState <NSObject>
@property (readonly) NSString *label;
@property (readonly) id <MTLDevice> device;
@end

#endif
