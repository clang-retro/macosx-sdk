/*
 * QTCaptureView.h: a view that shows the video of a capture session (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <AppKit/AppKit.h>
#import <QTKit/QTCaptureSession.h>
#import <QTKit/QTCaptureConnection.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
@class CIImage;

/* A capture view. */
@interface QTCaptureView : NSView {
@private
	void *_retro_QTCaptureView_reserved[1];
}
- (QTCaptureSession *)captureSession;
- (void)setCaptureSession:(QTCaptureSession *)captureSession;
- (NSArray *)availableVideoPreviewConnections;
- (QTCaptureConnection *)videoPreviewConnection;
- (void)setVideoPreviewConnection:(QTCaptureConnection *)videoPreviewConnection;
- (NSColor *)fillColor;
- (void)setFillColor:(NSColor *)fillColor;
- (BOOL)preservesAspectRatio;
- (void)setPreservesAspectRatio:(BOOL)preservesAspectRatio;
- (NSRect)previewBounds;
- (id)delegate;
- (void)setDelegate:(id)delegate;
@end

/* The method of the delegate of a capture view. */
@interface NSObject (QTCaptureViewDelegate)
- (CIImage *)view:(QTCaptureView *)view willDisplayImage:(CIImage *)image;
@end

#endif
