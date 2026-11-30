/*
 * QTCaptureLayer.h: a Core Animation layer that shows the video of a capture session (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QuartzCore/QuartzCore.h>
#import <QTKit/QTCaptureSession.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* A capture layer. */
@interface QTCaptureLayer : CALayer {
@private
	void *_retro_QTCaptureLayer_reserved[1];
}
+ (id)layerWithSession:(QTCaptureSession *)session;
- (id)initWithSession:(QTCaptureSession *)session;
- (QTCaptureSession *)session;
- (void)setSession:(QTCaptureSession *)session;
@end

#endif
