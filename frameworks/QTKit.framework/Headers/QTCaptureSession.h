/*
 * QTCaptureSession.h: the capture sessions that connect capture inputs to capture outputs (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureInput.h>
#import <QTKit/QTCaptureOutput.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
/* The notification of a runtime error, and the key of its error. */
QTKIT_EXTERN NSString *const QTCaptureSessionRuntimeErrorNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureSessionErrorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A capture session. */
@interface QTCaptureSession : NSObject {
@private
	void *_retro_QTCaptureSession_reserved[1];
}
- (NSArray *)inputs;
- (BOOL)addInput:(QTCaptureInput *)input error:(NSError **)errorPtr;
- (void)removeInput:(QTCaptureInput *)input;
- (NSArray *)outputs;
- (BOOL)addOutput:(QTCaptureOutput *)output error:(NSError **)errorPtr;
- (void)removeOutput:(QTCaptureOutput *)output;
- (void)startRunning;
- (void)stopRunning;
- (BOOL)isRunning;
@end

#endif
