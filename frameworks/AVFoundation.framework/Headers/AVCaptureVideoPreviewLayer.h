/*
 * AVCaptureVideoPreviewLayer.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@class AVCaptureConnection, AVCaptureSession, AVCaptureVideoPreviewLayerInternal;

/* The AVCaptureVideoPreviewLayer class. */
@interface AVCaptureVideoPreviewLayer : CALayer
{
@protected
	AVCaptureVideoPreviewLayerInternal *_internal;
}

@property(readonly, nonatomic) AVCaptureConnection *connection;
@property(retain, nonatomic) AVCaptureSession *session;
@property(copy) NSString *videoGravity;

/* Make a new layer with session. */
+ (id)layerWithSession:(AVCaptureSession *)session;

/* Make a new layer with session with no connection. */
+ (id)layerWithSessionWithNoConnection:(AVCaptureSession *)sessionWithNoConnection;

/* Initialize the receiver with session. */
- (id)initWithSession:(AVCaptureSession *)session;

/* Initialize the receiver with session with no connection. */
- (id)initWithSessionWithNoConnection:(AVCaptureSession *)sessionWithNoConnection;

/* Set session with no connection. */
- (void)setSessionWithNoConnection:(AVCaptureSession *)noConnection;

@end
