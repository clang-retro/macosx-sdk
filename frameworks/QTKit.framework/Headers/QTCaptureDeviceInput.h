/*
 * QTCaptureDeviceInput.h: the capture input of a capture device (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureInput.h>
#import <QTKit/QTCaptureDevice.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* The input of a device. */
@interface QTCaptureDeviceInput : QTCaptureInput {
@private
	void *_retro_QTCaptureDeviceInput_reserved[4];
}
+ (id)deviceInputWithDevice:(QTCaptureDevice *)device;
- (id)initWithDevice:(QTCaptureDevice *)device;
- (QTCaptureDevice *)device;
@end

#endif
