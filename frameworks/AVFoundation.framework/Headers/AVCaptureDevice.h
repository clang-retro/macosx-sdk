/*
 * AVCaptureDevice.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@class AVCaptureDeviceFormatInternal, AVCaptureDeviceInputSourceInternal, AVCaptureDeviceInternal, AVFrameRateRangeInternal;

@class AVCaptureDeviceFormat, AVCaptureDeviceInputSource;

enum {
	AVCaptureDevicePositionUnspecified = 0,
	AVCaptureDevicePositionBack = 1,
	AVCaptureDevicePositionFront = 2
};
typedef NSInteger AVCaptureDevicePosition;

enum {
	AVCaptureDeviceTransportControlsNotPlayingMode = 0,
	AVCaptureDeviceTransportControlsPlayingMode = 1
};
typedef NSInteger AVCaptureDeviceTransportControlsPlaybackMode;

typedef float AVCaptureDeviceTransportControlsSpeed;

enum {
	AVCaptureExposureModeLocked = 0,
	AVCaptureExposureModeAutoExpose = 1,
	AVCaptureExposureModeContinuousAutoExposure = 2
};
typedef NSInteger AVCaptureExposureMode;

enum {
	AVCaptureFlashModeOff = 0,
	AVCaptureFlashModeOn = 1,
	AVCaptureFlashModeAuto = 2
};
typedef NSInteger AVCaptureFlashMode;

enum {
	AVCaptureFocusModeLocked = 0,
	AVCaptureFocusModeAutoFocus = 1,
	AVCaptureFocusModeContinuousAutoFocus = 2
};
typedef NSInteger AVCaptureFocusMode;

enum {
	AVCaptureTorchModeOff = 0,
	AVCaptureTorchModeOn = 1,
	AVCaptureTorchModeAuto = 2
};
typedef NSInteger AVCaptureTorchMode;

enum {
	AVCaptureWhiteBalanceModeLocked = 0,
	AVCaptureWhiteBalanceModeAutoWhiteBalance = 1,
	AVCaptureWhiteBalanceModeContinuousAutoWhiteBalance = 2
};
typedef NSInteger AVCaptureWhiteBalanceMode;

AVF_EXPORT NSString *const AVCaptureDeviceWasConnectedNotification;
AVF_EXPORT NSString *const AVCaptureDeviceWasDisconnectedNotification;

/* The AVCaptureDevice class. */
@interface AVCaptureDevice : NSObject

@property(retain, nonatomic) AVCaptureDeviceFormat *activeFormat;
@property(retain, nonatomic) AVCaptureDeviceInputSource *activeInputSource;
@property(nonatomic) CMTime activeVideoMinFrameDuration;
@property(readonly, nonatomic, getter=isConnected) BOOL connected;
@property(readonly, nonatomic) NSArray *formats;
@property(readonly, nonatomic) NSArray *inputSources;
@property(readonly, nonatomic, getter=isInUseByAnotherApplication) BOOL inUseByAnotherApplication;
@property(readonly, nonatomic) NSArray *linkedDevices;
@property(readonly, nonatomic) NSString *localizedName;
@property(readonly, nonatomic) NSString *modelID;
@property(readonly, nonatomic, getter=isSuspended) BOOL suspended;
@property(readonly, nonatomic) int32_t transportType;
@property(readonly, nonatomic) NSString *uniqueID;

/* Default device with media type. */
+ (AVCaptureDevice *)defaultDeviceWithMediaType:(NSString *)mediaType;

/* Devices. */
+ (NSArray *)devices;

/* Make a new devices with media type. */
+ (NSArray *)devicesWithMediaType:(NSString *)mediaType;

/* Make a new device with unique ID. */
+ (AVCaptureDevice *)deviceWithUniqueID:(NSString *)uniqueID;

/* Tell if the receiver has media type. */
- (BOOL)hasMediaType:(NSString *)hasMediaType;

/* Lock for configuration. */
- (BOOL)lockForConfiguration:(NSError **)configuration;

/* Tell if the receiver supports AV capture session preset. */
- (BOOL)supportsAVCaptureSessionPreset:(NSString *)supportsAVCaptureSessionPreset;

/* Unlock for configuration. */
- (void)unlockForConfiguration;

@end

@interface AVCaptureDevice (AVCaptureDeviceExposure)

@property(readonly, nonatomic, getter=isAdjustingExposure) BOOL adjustingExposure;
@property(nonatomic) AVCaptureExposureMode exposureMode;
@property(nonatomic) CGPoint exposurePointOfInterest;
@property(readonly, nonatomic, getter=isExposurePointOfInterestSupported) BOOL exposurePointOfInterestSupported;

/* Tell if the receiver is exposure mode supported. */
- (BOOL)isExposureModeSupported:(AVCaptureExposureMode)exposureModeSupported;

@end

@interface AVCaptureDevice (AVCaptureDeviceFlash)

@property(nonatomic) AVCaptureFlashMode flashMode;
@property(readonly, nonatomic) BOOL hasFlash;

/* Tell if the receiver is flash mode supported. */
- (BOOL)isFlashModeSupported:(AVCaptureFlashMode)flashModeSupported;

@end

@interface AVCaptureDevice (AVCaptureDeviceFocus)

@property(readonly, nonatomic, getter=isAdjustingFocus) BOOL adjustingFocus;
@property(nonatomic) AVCaptureFocusMode focusMode;
@property(nonatomic) CGPoint focusPointOfInterest;
@property(readonly, nonatomic, getter=isFocusPointOfInterestSupported) BOOL focusPointOfInterestSupported;

/* Tell if the receiver is focus mode supported. */
- (BOOL)isFocusModeSupported:(AVCaptureFocusMode)focusModeSupported;

@end

@interface AVCaptureDevice (AVCaptureDevicePosition)

@property(readonly, nonatomic) AVCaptureDevicePosition position;

@end

@interface AVCaptureDevice (AVCaptureDeviceTorch)

@property(readonly, nonatomic) BOOL hasTorch;
@property(nonatomic) AVCaptureTorchMode torchMode;

/* Tell if the receiver is torch mode supported. */
- (BOOL)isTorchModeSupported:(AVCaptureTorchMode)torchModeSupported;

@end

@interface AVCaptureDevice (AVCaptureDeviceTransportControls)

@property(readonly, nonatomic) AVCaptureDeviceTransportControlsPlaybackMode transportControlsPlaybackMode;
@property(readonly, nonatomic) AVCaptureDeviceTransportControlsSpeed transportControlsSpeed;
@property(readonly, nonatomic) BOOL transportControlsSupported;

/* Set transport controls playback mode speed. */
- (void)setTransportControlsPlaybackMode:(AVCaptureDeviceTransportControlsPlaybackMode)transportControlsPlaybackMode speed:(AVCaptureDeviceTransportControlsSpeed)speed;

@end

@interface AVCaptureDevice (AVCaptureDeviceWhiteBalance)

@property(readonly, nonatomic, getter=isAdjustingWhiteBalance) BOOL adjustingWhiteBalance;
@property(nonatomic) AVCaptureWhiteBalanceMode whiteBalanceMode;

/* Tell if the receiver is white balance mode supported. */
- (BOOL)isWhiteBalanceModeSupported:(AVCaptureWhiteBalanceMode)whiteBalanceModeSupported;

@end

/* The AVCaptureDeviceFormat class. */
@interface AVCaptureDeviceFormat : NSObject
{
@protected
	AVCaptureDeviceFormatInternal *_internal;
}

@property(readonly, nonatomic) CMFormatDescriptionRef formatDescription;
@property(readonly, nonatomic) NSString *mediaType;
@property(readonly, nonatomic) NSArray *videoSupportedFrameRateRanges;

@end

/* The AVCaptureDeviceInputSource class. */
@interface AVCaptureDeviceInputSource : NSObject
{
@protected
	AVCaptureDeviceInputSourceInternal *_internal;
}

@property(readonly, nonatomic) NSString *inputSourceID;
@property(readonly, nonatomic) NSString *localizedName;

@end

/* The AVFrameRateRange class. */
@interface AVFrameRateRange : NSObject
{
@protected
	AVFrameRateRangeInternal *_internal;
}

@property(readonly) CMTime maxFrameDuration;
@property(readonly) Float64 maxFrameRate;
@property(readonly) CMTime minFrameDuration;
@property(readonly) Float64 minFrameRate;

@end
