/*
 * NSOpenGLLayer.h: a Core Animation layer that draws with an
 * NSOpenGLContext (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSOpenGL.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <QuartzCore/CAOpenGLLayer.h>

@class NSOpenGLContext, NSOpenGLPixelFormat, NSView;

/* A layer that draws with OpenGL. */
@interface NSOpenGLLayer : CAOpenGLLayer {
@private
	void *_retro_NSOpenGLLayer_reserved[4];
}
/* Get and set the view of the layer. */
- (NSView *)view;
- (void)setView:(NSView *)view;
/* Get and set the pixel format of the layer. */
- (NSOpenGLPixelFormat *)openGLPixelFormat;
- (void)setOpenGLPixelFormat:(NSOpenGLPixelFormat *)format;
/* Get and set the context of the layer. */
- (NSOpenGLContext *)openGLContext;
- (void)setOpenGLContext:(NSOpenGLContext *)context;
/* Return the pixel format for the displays of MASK. */
- (NSOpenGLPixelFormat *)openGLPixelFormatForDisplayMask:(uint32_t)mask;
/* Return a context for PIXELFORMAT. */
- (NSOpenGLContext *)openGLContextForPixelFormat:(NSOpenGLPixelFormat *)pixelFormat;
/* Return YES when the layer must draw at TIMEINTERVAL. */
- (BOOL)canDrawInOpenGLContext:(NSOpenGLContext *)context pixelFormat:(NSOpenGLPixelFormat *)pixelFormat forLayerTime:(CFTimeInterval)t displayTime:(const CVTimeStamp *)ts;
/* Draw the layer in CONTEXT. */
- (void)drawInOpenGLContext:(NSOpenGLContext *)context pixelFormat:(NSOpenGLPixelFormat *)pixelFormat forLayerTime:(CFTimeInterval)t displayTime:(const CVTimeStamp *)ts;
@end
#endif
