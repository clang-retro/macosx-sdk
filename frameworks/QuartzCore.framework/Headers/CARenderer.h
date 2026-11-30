/*
 * CARenderer.h: a renderer that draws a layer tree into an OpenGL
 * context of the program (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#import <QuartzCore/CVBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A renderer. Call -beginFrameAtTime:timeStamp:, -render and -endFrame
 * for each frame. */
@interface CARenderer : NSObject {
@private
	struct CARendererPriv *_priv;
}
/* CTX is a CGLContextObj. */
+ (CARenderer *)rendererWithCGLContext:(void *)ctx options:(NSDictionary *)dict;
- (CALayer *)layer;
- (void)setLayer:(CALayer *)layer;
- (CGRect)bounds;
- (void)setBounds:(CGRect)r;
- (void)beginFrameAtTime:(CFTimeInterval)t timeStamp:(CVTimeStamp *)ts;
- (CGRect)updateBounds;
- (void)addUpdateRect:(CGRect)r;
- (void)render;
- (CFTimeInterval)nextFrameTime;
- (void)endFrame;
@end

#endif
