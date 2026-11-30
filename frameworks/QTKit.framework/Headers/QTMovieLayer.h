/*
 * QTMovieLayer.h: a Core Animation layer that shows a movie (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <QuartzCore/QuartzCore.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class QTMovie;

/* A movie layer. */
@interface QTMovieLayer : CALayer {
@private
	void *_retro_QTMovieLayer_reserved[1];
}
+ (id)layerWithMovie:(QTMovie *)movie;
- (id)initWithMovie:(QTMovie *)movie;
- (QTMovie *)movie;
- (void)setMovie:(QTMovie *)movie;
@end

#endif
