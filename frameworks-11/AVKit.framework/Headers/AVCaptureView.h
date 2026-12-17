/*
 * AVCaptureView.h: a view that shows a capture preview and the
 * standard capture controls (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVKit documentation.
 */
#import <AVKit/AVKitDefines.h>
#import <AVFoundation/AVFoundation.h>

@class AVCaptureFileOutput;
@protocol AVCaptureViewDelegate;

/* The style of the capture controls. */
enum {
	AVCaptureViewControlsStyleInline = 0,
	AVCaptureViewControlsStyleFloating = 1,
	AVCaptureViewControlsStyleInlineDeviceSelection = 2,
	AVCaptureViewControlsStyleDefault = AVCaptureViewControlsStyleInline
};
typedef NSInteger AVCaptureViewControlsStyle;

/* A view that shows a capture session and its controls. */
@interface AVCaptureView : NSView
@property (readonly) AVCaptureSession *session;
- (void)setSession:(AVCaptureSession *)session showVideoPreview:(BOOL)showVideoPreview
		showAudioPreview:(BOOL)showAudioPreview;
@property (readonly) AVCaptureFileOutput *fileOutput;
@property (assign) id <AVCaptureViewDelegate> delegate;
@property AVCaptureViewControlsStyle controlsStyle;
@property (copy) NSString *videoGravity;
@end

/* The methods that tell the delegate to start a recording. */
@protocol AVCaptureViewDelegate <NSObject>
- (void)captureView:(AVCaptureView *)captureView
		startRecordingToFileOutput:(AVCaptureFileOutput *)fileOutput;
@end
