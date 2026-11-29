/*
 * NSOpenGL.h: the OpenGL pixel formats, contexts and pixel buffers of
 * the Application Kit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#include <stdint.h>
#import <OpenGL/gl.h>
#import <OpenGL/OpenGL.h>

@class NSData, NSScreen, NSView;

/* The global options of OpenGL. */
typedef enum {
	NSOpenGLGOFormatCacheSize = 501,
	NSOpenGLGOClearFormatCache = 502,
	NSOpenGLGORetainRenderers = 503,
	NSOpenGLGOResetLibrary = 504
} NSOpenGLGlobalOption;

APPKIT_EXTERN void NSOpenGLSetOption(NSOpenGLGlobalOption pname, GLint param);
APPKIT_EXTERN void NSOpenGLGetOption(NSOpenGLGlobalOption pname, GLint *param);
APPKIT_EXTERN void NSOpenGLGetVersion(GLint *major, GLint *minor);

/* The attributes of a pixel format. */
enum {
	NSOpenGLPFAAllRenderers = 1,
	NSOpenGLPFADoubleBuffer = 5,
	NSOpenGLPFAStereo = 6,
	NSOpenGLPFAAuxBuffers = 7,
	NSOpenGLPFAColorSize = 8,
	NSOpenGLPFAAlphaSize = 11,
	NSOpenGLPFADepthSize = 12,
	NSOpenGLPFAStencilSize = 13,
	NSOpenGLPFAAccumSize = 14,
	NSOpenGLPFAMinimumPolicy = 51,
	NSOpenGLPFAMaximumPolicy = 52,
	NSOpenGLPFAOffScreen = 53,
	NSOpenGLPFAFullScreen = 54,
	NSOpenGLPFASampleBuffers = 55,
	NSOpenGLPFASamples = 56,
	NSOpenGLPFAAuxDepthStencil = 57,
	NSOpenGLPFAColorFloat = 58,
	NSOpenGLPFAMultisample = 59,
	NSOpenGLPFASupersample = 60,
	NSOpenGLPFASampleAlpha = 61,
	NSOpenGLPFARendererID = 70,
	NSOpenGLPFASingleRenderer = 71,
	NSOpenGLPFANoRecovery = 72,
	NSOpenGLPFAAccelerated = 73,
	NSOpenGLPFAClosestPolicy = 74,
	NSOpenGLPFARobust = 75,
	NSOpenGLPFABackingStore = 76,
	NSOpenGLPFAMPSafe = 78,
	NSOpenGLPFAWindow = 80,
	NSOpenGLPFAMultiScreen = 81,
	NSOpenGLPFACompliant = 83,
	NSOpenGLPFAScreenMask = 84,
	NSOpenGLPFAPixelBuffer = 90,
	NSOpenGLPFAAllowOfflineRenderers = 96,
	NSOpenGLPFAVirtualScreenCount = 128
};
typedef uint32_t NSOpenGLPixelFormatAttribute;

/* A pixel format: the buffers and the renderers of a context. */
@interface NSOpenGLPixelFormat : NSObject <NSCoding> {
@private
	void *_retro_NSOpenGLPixelFormat_reserved[4];
}
- (id)initWithAttributes:(const NSOpenGLPixelFormatAttribute *)attribs;
- (id)initWithData:(NSData *)attribs;
- (id)initWithCGLPixelFormatObj:(void *)format AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSData *)attributes;
- (void)setAttributes:(NSData *)attribs;
- (void)getValues:(GLint *)vals forAttribute:(NSOpenGLPixelFormatAttribute)attrib forVirtualScreen:(GLint)screen;
- (GLint)numberOfVirtualScreens;
- (void *)CGLPixelFormatObj;
@end

/* An off-screen buffer that a context can draw into (10.3 and later). */
@interface NSOpenGLPixelBuffer : NSObject {
@private
	void *_retro_NSOpenGLPixelBuffer_reserved[6];
}
- (id)initWithTextureTarget:(GLenum)target textureInternalFormat:(GLenum)format textureMaxMipMapLevel:(GLint)maxLevel pixelsWide:(GLsizei)pixelsWide pixelsHigh:(GLsizei)pixelsHigh;
- (id)initWithCGLPBufferObj:(void *)pbuffer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void *)CGLPBufferObj AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (GLsizei)pixelsWide;
- (GLsizei)pixelsHigh;
- (GLenum)textureTarget;
- (GLenum)textureInternalFormat;
- (GLint)textureMaxMipMapLevel;
@end

/* The parameters of a context. */
typedef enum {
	NSOpenGLCPSwapRectangle = 200,
	NSOpenGLCPSwapRectangleEnable = 201,
	NSOpenGLCPRasterizationEnable = 221,
	NSOpenGLCPSwapInterval = 222,
	NSOpenGLCPSurfaceOrder = 235,
	NSOpenGLCPSurfaceOpacity = 236,
	NSOpenGLCPStateValidation = 301
} NSOpenGLContextParameter;

/* An OpenGL context that draws into a view, the screen or a pixel
   buffer. */
@interface NSOpenGLContext : NSObject {
@private
	void *_retro_NSOpenGLContext_reserved[4];
}
- (id)initWithFormat:(NSOpenGLPixelFormat *)format shareContext:(NSOpenGLContext *)share;
- (id)initWithCGLContextObj:(void *)context AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setFullScreen;
- (void)setOffScreen:(void *)baseaddr width:(GLsizei)width height:(GLsizei)height rowbytes:(GLint)rowbytes;
- (void)clearDrawable;
- (void)setView:(NSView *)view;
- (NSView *)view;
- (void)setPixelBuffer:(NSOpenGLPixelBuffer *)pixelBuffer cubeMapFace:(GLenum)face mipMapLevel:(GLint)level currentVirtualScreen:(GLint)screen AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSOpenGLPixelBuffer *)pixelBuffer AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (GLenum)pixelBufferCubeMapFace AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (GLint)pixelBufferMipMapLevel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setTextureImageToPixelBuffer:(NSOpenGLPixelBuffer *)pixelBuffer colorBuffer:(GLenum)source AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)flushBuffer;
- (void)update;
- (void)copyAttributesFromContext:(NSOpenGLContext *)context withMask:(GLbitfield)mask;
- (void)setValues:(const GLint *)vals forParameter:(NSOpenGLContextParameter)param;
- (void)getValues:(GLint *)vals forParameter:(NSOpenGLContextParameter)param;
- (void)setCurrentVirtualScreen:(GLint)screen;
- (GLint)currentVirtualScreen;
- (void)createTexture:(GLenum)target fromView:(NSView *)view internalFormat:(GLenum)format;
- (void *)CGLContextObj;
- (void)makeCurrentContext;
+ (void)clearCurrentContext;
+ (NSOpenGLContext *)currentContext;
@end
