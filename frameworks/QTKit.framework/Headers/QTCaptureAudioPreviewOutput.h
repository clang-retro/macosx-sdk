/*
 * QTCaptureAudioPreviewOutput.h: a capture output that plays the captured audio (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureOutput.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* An audio preview output. */
@interface QTCaptureAudioPreviewOutput : QTCaptureOutput {
@private
	void *_retro_QTCaptureAudioPreviewOutput_reserved[4];
}
- (NSString *)outputDeviceUniqueID;
- (void)setOutputDeviceUniqueID:(NSString *)uniqueID;
- (float)volume;
- (void)setVolume:(float)volume;
@end

#endif
