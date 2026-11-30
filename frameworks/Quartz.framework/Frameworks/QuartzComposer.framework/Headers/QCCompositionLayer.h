/*
 * QCCompositionLayer.h: a Core Animation layer that renders a Quartz
 * Composer composition (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <QuartzCore/QuartzCore.h>
#import <QuartzComposer/QCCompositionRenderer.h>
#import <QuartzComposer/QCComposition.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@interface QCCompositionLayer : CAOpenGLLayer <QCCompositionRenderer>
{
@private
	void *_layerPrivate;
}
+ (QCCompositionLayer *)compositionLayerWithFile:(NSString *)path;
+ (QCCompositionLayer *)compositionLayerWithComposition:(QCComposition *)composition;
- (id)initWithFile:(NSString *)path;
- (id)initWithComposition:(QCComposition *)composition;
- (QCComposition *)composition;
@end

#endif
