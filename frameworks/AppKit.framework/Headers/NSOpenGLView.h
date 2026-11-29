/*
 * NSOpenGLView.h: a view that draws with OpenGL.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSOpenGL.h>

/* A view with an OpenGL context and a pixel format. */
@interface NSOpenGLView : NSView {
@private
	void *_retro_NSOpenGLView_reserved[4];
}
+ (NSOpenGLPixelFormat *)defaultPixelFormat;
- (id)initWithFrame:(NSRect)frameRect pixelFormat:(NSOpenGLPixelFormat *)format;
- (void)setOpenGLContext:(NSOpenGLContext *)context;
- (NSOpenGLContext *)openGLContext;
- (void)clearGLContext;
- (void)update;
- (void)reshape;
- (void)setPixelFormat:(NSOpenGLPixelFormat *)pixelFormat;
- (NSOpenGLPixelFormat *)pixelFormat;
- (void)prepareOpenGL AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
