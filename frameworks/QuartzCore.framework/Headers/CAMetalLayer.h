/*
 * CAMetalLayer.h: a layer that shows the textures that Metal draws
 * (macOS 10.11 and later). Only the macOS 11 sysroot has Metal.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
#import <Metal/MTLPixelFormat.h>
#import <Metal/MTLDrawable.h>

@protocol MTLDevice, MTLTexture;
@class CAMetalLayer;

/* A texture of a CAMetalLayer that the program draws into and then
 * presents. */
@protocol CAMetalDrawable <MTLDrawable>
@property (readonly) id <MTLTexture> texture;
@property (readonly) CAMetalLayer *layer;
@end

/* A layer whose contents are Metal textures. */
@interface CAMetalLayer : CALayer
@property (retain) id <MTLDevice> device;
@property MTLPixelFormat pixelFormat;
/* YES: the textures are only render targets (faster). */
@property BOOL framebufferOnly;
@property CGSize drawableSize;
/* Returns the next texture to draw into; it waits when there is none. */
- (id <CAMetalDrawable>)nextDrawable;
/* The count of drawables, 2 or 3 (10.13.2 and later). */
@property NSUInteger maximumDrawableCount;
@property BOOL presentsWithTransaction;
@property CGColorSpaceRef colorspace;
@property BOOL wantsExtendedDynamicRangeContent;
@property BOOL displaySyncEnabled;
@property BOOL allowsNextDrawableTimeout;
@end
#endif
