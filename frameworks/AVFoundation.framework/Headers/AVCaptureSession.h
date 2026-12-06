/*
 * AVCaptureSession.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVCaptureInput.h>
#import <AVFoundation/AVCaptureVideoPreviewLayer.h>

@class AVCaptureOutput, AVCaptureAudioChannelInternal, AVCaptureConnectionInternal, AVCaptureSessionInternal;

enum {
	AVCaptureVideoOrientationPortrait = 1,
	AVCaptureVideoOrientationPortraitUpsideDown = 2,
	AVCaptureVideoOrientationLandscapeRight = 3,
	AVCaptureVideoOrientationLandscapeLeft = 4
};
typedef NSInteger AVCaptureVideoOrientation;

enum {
	AVVideoFieldModeBoth = 0,
	AVVideoFieldModeTopOnly = 1,
	AVVideoFieldModeBottomOnly = 2,
	AVVideoFieldModeDeinterlace = 3
};
typedef NSInteger AVVideoFieldMode;

AVF_EXPORT NSString *const AVCaptureSessionDidStartRunningNotification;
AVF_EXPORT NSString *const AVCaptureSessionDidStopRunningNotification;
AVF_EXPORT NSString *const AVCaptureSessionErrorKey;
AVF_EXPORT NSString *const AVCaptureSessionPreset1280x720;
AVF_EXPORT NSString *const AVCaptureSessionPreset320x240;
AVF_EXPORT NSString *const AVCaptureSessionPreset352x288;
AVF_EXPORT NSString *const AVCaptureSessionPreset640x480;
AVF_EXPORT NSString *const AVCaptureSessionPreset960x540;
AVF_EXPORT NSString *const AVCaptureSessionPresetHigh;
AVF_EXPORT NSString *const AVCaptureSessionPresetLow;
AVF_EXPORT NSString *const AVCaptureSessionPresetMedium;
AVF_EXPORT NSString *const AVCaptureSessionPresetPhoto;
AVF_EXPORT NSString *const AVCaptureSessionRuntimeErrorNotification;

/* The AVCaptureAudioChannel class. */
@interface AVCaptureAudioChannel : NSObject
{
@private
	AVCaptureAudioChannelInternal *_internal;
}

@property(readonly, nonatomic) float averagePowerLevel;
@property(nonatomic, getter=isEnabled) BOOL enabled;
@property(readonly, nonatomic) float peakHoldLevel;
@property(nonatomic) float volume;

@end

/* The AVCaptureConnection class. */
@interface AVCaptureConnection : NSObject
{
@private
	AVCaptureConnectionInternal *_internal;
}

@property(readonly, nonatomic, getter=isActive) BOOL active;
@property(readonly, nonatomic) NSArray *audioChannels;
@property(nonatomic) BOOL automaticallyAdjustsVideoMirroring;
@property(nonatomic, getter=isEnabled) BOOL enabled;
@property(readonly, nonatomic) NSArray *inputPorts;
@property(readonly, nonatomic) AVCaptureOutput *output;
@property(readonly, nonatomic, getter=isVideoFieldModeSupported) BOOL supportsVideoFieldMode;
@property(readonly, nonatomic, getter=isVideoMinFrameDurationSupported) BOOL supportsVideoMinFrameDuration;
@property(readonly, nonatomic, getter=isVideoMirroringSupported) BOOL supportsVideoMirroring;
@property(readonly, nonatomic, getter=isVideoOrientationSupported) BOOL supportsVideoOrientation;
@property(nonatomic) AVVideoFieldMode videoFieldMode;
@property(nonatomic) CMTime videoMinFrameDuration;
@property(nonatomic, getter=isVideoMirrored) BOOL videoMirrored;
@property(nonatomic) AVCaptureVideoOrientation videoOrientation;
@property(readonly, nonatomic) AVCaptureVideoPreviewLayer *videoPreviewLayer;

/* Make a new connection with input port video preview layer. */
+ (AVCaptureConnection *)connectionWithInputPort:(AVCaptureInputPort *)inputPort videoPreviewLayer:(AVCaptureVideoPreviewLayer *)videoPreviewLayer;

/* Make a new connection with input ports output. */
+ (AVCaptureConnection *)connectionWithInputPorts:(NSArray *)inputPorts output:(AVCaptureOutput *)output;

/* Initialize the receiver with input port video preview layer. */
- (id)initWithInputPort:(AVCaptureInputPort *)inputPort videoPreviewLayer:(AVCaptureVideoPreviewLayer *)videoPreviewLayer;

/* Initialize the receiver with input ports output. */
- (id)initWithInputPorts:(NSArray *)inputPorts output:(AVCaptureOutput *)output;

@end

/* The AVCaptureSession class. */
@interface AVCaptureSession : NSObject
{
@private
	AVCaptureSessionInternal *_internal;
}

@property(readonly, nonatomic) NSArray *inputs;
@property(readonly, nonatomic) NSArray *outputs;
@property(readonly, nonatomic, getter=isRunning) BOOL running;
@property(copy, nonatomic) NSString *sessionPreset;

/* Add connection. */
- (void)addConnection:(AVCaptureConnection *)connection;

/* Add input. */
- (void)addInput:(AVCaptureInput *)input;

/* Add input with no connections. */
- (void)addInputWithNoConnections:(AVCaptureInput *)noConnections;

/* Add output. */
- (void)addOutput:(AVCaptureOutput *)output;

/* Add output with no connections. */
- (void)addOutputWithNoConnections:(AVCaptureOutput *)noConnections;

/* Begin configuration. */
- (void)beginConfiguration;

/* Tell if the receiver can add connection. */
- (BOOL)canAddConnection:(AVCaptureConnection *)addConnection;

/* Tell if the receiver can add input. */
- (BOOL)canAddInput:(AVCaptureInput *)addInput;

/* Tell if the receiver can add output. */
- (BOOL)canAddOutput:(AVCaptureOutput *)addOutput;

/* Tell if the receiver can set session preset. */
- (BOOL)canSetSessionPreset:(NSString *)setSessionPreset;

/* Commit configuration. */
- (void)commitConfiguration;

/* Remove connection. */
- (void)removeConnection:(AVCaptureConnection *)connection;

/* Remove input. */
- (void)removeInput:(AVCaptureInput *)input;

/* Remove output. */
- (void)removeOutput:(AVCaptureOutput *)output;

/* Start running. */
- (void)startRunning;

/* Stop running. */
- (void)stopRunning;

@end

/* The iFrame presets of 10.8. */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
AVF_EXPORT NSString *const AVCaptureSessionPresetiFrame960x540;
AVF_EXPORT NSString *const AVCaptureSessionPresetiFrame1280x720;
#endif
