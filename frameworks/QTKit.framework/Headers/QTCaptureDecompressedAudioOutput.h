/*
 * QTCaptureDecompressedAudioOutput.h: a capture output that gives each
 * buffer of decompressed audio (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureOutput.h>
#import <QTKit/QTCaptureConnection.h>
#import <QTKit/QTSampleBuffer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A decompressed audio output. The size of the class is not measured:
   do not make a subclass of it on i386. */
@interface QTCaptureDecompressedAudioOutput : QTCaptureOutput {
@private
	void *_retro_QTCaptureDecompressedAudioOutput_reserved[4];
}
- (id)delegate;
- (void)setDelegate:(id)delegate;
@end

/* The method of the delegate of a decompressed audio output. */
@interface NSObject (QTCaptureDecompressedAudioOutputDelegate)
- (void)captureOutput:(QTCaptureOutput *)captureOutput didOutputAudioSampleBuffer:(QTSampleBuffer *)sampleBuffer
       fromConnection:(QTCaptureConnection *)connection;
@end

#endif
