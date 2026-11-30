/*
 * CAOpenGLLayer.h: a layer whose contents OpenGL draws (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#import <QuartzCore/CVBase.h>
#import <OpenGL/OpenGL.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A layer with an OpenGL context. Subclasses override the drawing
 * methods. */
@interface CAOpenGLLayer : CALayer {
@private
	struct _CAOpenGLLayerPrivate *_glPriv;
}
- (BOOL)isAsynchronous;
- (void)setAsynchronous:(BOOL)flag;
- (BOOL)canDrawInCGLContext:(CGLContextObj)glContext pixelFormat:(CGLPixelFormatObj)pixelFormat
               forLayerTime:(CFTimeInterval)timeInterval displayTime:(const CVTimeStamp *)timeStamp;
- (void)drawInCGLContext:(CGLContextObj)glContext pixelFormat:(CGLPixelFormatObj)pixelFormat
            forLayerTime:(CFTimeInterval)timeInterval displayTime:(const CVTimeStamp *)timeStamp;
- (CGLPixelFormatObj)copyCGLPixelFormatForDisplayMask:(uint32_t)mask;
- (void)releaseCGLPixelFormat:(CGLPixelFormatObj)pf;
- (CGLContextObj)copyCGLContextForPixelFormat:(CGLPixelFormatObj)pf;
- (void)releaseCGLContext:(CGLContextObj)ctx;
@end

#endif
