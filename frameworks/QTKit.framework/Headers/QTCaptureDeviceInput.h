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

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
/* The input of a device. */
@interface QTCaptureDeviceInput : QTCaptureInput {
@private
	void *_retro_QTCaptureDeviceInput_reserved[1];
}
+ (id)deviceInputWithDevice:(QTCaptureDevice *)device;
- (id)initWithDevice:(QTCaptureDevice *)device;
- (QTCaptureDevice *)device;
@end

#endif
