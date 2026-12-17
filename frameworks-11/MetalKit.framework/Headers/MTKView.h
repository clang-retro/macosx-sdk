/*
 * MTKView.h: a view that draws its contents with Metal (10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MetalKit documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzCore/CAMetalLayer.h>
#import <Metal/Metal.h>
#import <MetalKit/MTKDefines.h>

@protocol MTKViewDelegate;

@interface MTKView : NSView

- (instancetype)initWithFrame:(CGRect)frameRect device:(id <MTLDevice>)device;
- (instancetype)initWithCoder:(NSCoder *)coder;

@property (nonatomic, weak) id <MTKViewDelegate> delegate;
@property (nonatomic, retain) id <MTLDevice> device;
@property (nonatomic, readonly) id <CAMetalDrawable> currentDrawable;
@property (nonatomic) BOOL framebufferOnly;
@property (nonatomic) BOOL presentsWithTransaction;
@property (nonatomic) CGColorSpaceRef colorspace;
@property (nonatomic) MTLPixelFormat colorPixelFormat;
@property (nonatomic) MTLPixelFormat depthStencilPixelFormat;
@property (nonatomic) NSUInteger sampleCount;
@property (nonatomic) MTLClearColor clearColor;
@property (nonatomic) double clearDepth;
@property (nonatomic) uint32_t clearStencil;
@property (nonatomic, readonly) id <MTLTexture> depthStencilTexture;
@property (nonatomic, readonly) id <MTLTexture> multisampleColorTexture;
@property (nonatomic, readonly) MTLRenderPassDescriptor *currentRenderPassDescriptor;
@property (nonatomic) NSInteger preferredFramesPerSecond;
@property (nonatomic) BOOL enableSetNeedsDisplay;
@property (nonatomic) BOOL autoResizeDrawable;
@property (nonatomic) CGSize drawableSize;
@property (nonatomic, readonly) CGSize preferredDrawableSize;
@property (nonatomic, getter=isPaused) BOOL paused;

/* Release the depth, stencil and multisample textures. */
- (void)releaseDrawables;

/* Draw one frame now. */
- (void)draw;

@end

/* The object that draws the contents of an MTKView. */
@protocol MTKViewDelegate <NSObject>
- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size;
- (void)drawInMTKView:(MTKView *)view;
@end
