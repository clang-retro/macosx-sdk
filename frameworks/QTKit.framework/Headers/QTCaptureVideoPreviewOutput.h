/*
 * QTCaptureVideoPreviewOutput.h: a capture output for the preview of video in a visual context (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureOutput.h>
#import <QTKit/QTCaptureConnection.h>
#import <QTKit/QTSampleBuffer.h>
#import <QuickTime/QuickTime.h>
#import <QuartzCore/CoreVideo.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* A video preview output. */
@interface QTCaptureVideoPreviewOutput : QTCaptureOutput {
@private
	void *_retro_QTCaptureVideoPreviewOutput_reserved[3];
}
- (NSDictionary *)pixelBufferAttributes;
- (void)setPixelBufferAttributes:(NSDictionary *)pixelBufferAttributes;
- (QTVisualContextRef)visualContextForConnection:(QTCaptureConnection *)connection;
- (void)setVisualContext:(QTVisualContextRef)visualContext forConnection:(QTCaptureConnection *)connection;
- (void)outputVideoFrame:(CVImageBufferRef)videoFrame withSampleBuffer:(QTSampleBuffer *)sampleBuffer
          fromConnection:(QTCaptureConnection *)connection;
- (id)delegate;
- (void)setDelegate:(id)delegate;
@end

/* The method of the delegate of a video preview output. */
@interface NSObject (QTCaptureVideoPreviewOutputDelegate)
- (void)captureOutput:(QTCaptureOutput *)captureOutput didOutputVideoFrame:(CVImageBufferRef)videoFrame
     withSampleBuffer:(QTSampleBuffer *)sampleBuffer fromConnection:(QTCaptureConnection *)connection;
@end

#endif
