/*
 * AVCaptureInput.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVCaptureDevice.h>

@class AVCaptureDeviceInputInternal, AVCaptureInputInternal, AVCaptureInputPortInternal, AVCaptureScreenInputInternal;

AVF_EXPORT NSString *const AVCaptureInputPortFormatDescriptionDidChangeNotification;

/* The AVCaptureInput class. */
@interface AVCaptureInput : NSObject

@property(readonly, nonatomic) NSArray *ports;

@end

/* The AVCaptureDeviceInput class. */
@interface AVCaptureDeviceInput : AVCaptureInput
{
@private
	AVCaptureDeviceInputInternal *_internal;
}

@property(readonly, nonatomic) AVCaptureDevice *device;

/* Device input with device error. */
+ (id)deviceInputWithDevice:(AVCaptureDevice *)device error:(NSError **)error;

/* Initialize the receiver with device error. */
- (id)initWithDevice:(AVCaptureDevice *)device error:(NSError **)error;

@end

/* The AVCaptureInputPort class. */
@interface AVCaptureInputPort : NSObject

@property(nonatomic, getter=isEnabled) BOOL enabled;
@property(readonly, nonatomic) CMFormatDescriptionRef formatDescription;
@property(readonly, nonatomic) AVCaptureInput *input;
@property(readonly, nonatomic) NSString *mediaType;

@end

/* The AVCaptureScreenInput class. */
@interface AVCaptureScreenInput : AVCaptureInput
{
@private
	AVCaptureScreenInputInternal *_internal;
}

@property(nonatomic) BOOL capturesMouseClicks;
@property(nonatomic) CGRect cropRect;
@property(nonatomic) CMTime minFrameDuration;
@property(nonatomic) CGFloat scaleFactor;

/* Initialize the receiver with display ID. */
- (id)initWithDisplayID:(CGDirectDisplayID)displayID;

@end
