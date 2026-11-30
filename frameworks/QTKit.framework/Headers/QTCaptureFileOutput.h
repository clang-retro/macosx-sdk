/*
 * QTCaptureFileOutput.h: the abstract class of the capture outputs that record to a file (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureOutput.h>
#import <QTKit/QTCaptureConnection.h>
#import <QTKit/QTCompressionOptions.h>
#import <QTKit/QTSampleBuffer.h>
#import <QTKit/QTTime.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
/* Where the samples in the buffer go when the output file changes. */
enum {
	QTCaptureFileOutputBufferDestinationNewFile = 1,
	QTCaptureFileOutputBufferDestinationOldFile = 2
};
typedef unsigned int QTCaptureFileOutputBufferDestination;

/* A file output. */
@interface QTCaptureFileOutput : QTCaptureOutput {
@private
	void *_retro_QTCaptureFileOutput_reserved[1];
}
- (NSURL *)outputFileURL;
- (void)recordToOutputFileURL:(NSURL *)url;
- (void)recordToOutputFileURL:(NSURL *)url bufferDestination:(QTCaptureFileOutputBufferDestination)bufferDestination;
- (QTCompressionOptions *)compressionOptionsForConnection:(QTCaptureConnection *)connection;
- (void)setCompressionOptions:(QTCompressionOptions *)compressionOptions forConnection:(QTCaptureConnection *)connection;
- (NSSize)maximumVideoSize;
- (void)setMaximumVideoSize:(NSSize)maximumVideoSize;
- (unsigned long long)recordedFileSize;
- (QTTime)recordedDuration;
- (QTTime)maximumRecordedDuration;
- (void)setMaximumRecordedDuration:(QTTime)maximumRecordedDuration;
- (unsigned long long)maximumRecordedFileSize;
- (void)setMaximumRecordedFileSize:(unsigned long long)maximumRecordedFileSize;
- (id)delegate;
- (void)setDelegate:(id)delegate;
@end

/* The methods of the delegate of a file output. */
@interface NSObject (QTCaptureFileOutputDelegate)
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput didOutputSampleBuffer:(QTSampleBuffer *)sampleBuffer
       fromConnection:(QTCaptureConnection *)connection;
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput willStartRecordingToOutputFileAtURL:(NSURL *)fileURL
       forConnections:(NSArray *)connections;
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput didStartRecordingToOutputFileAtURL:(NSURL *)fileURL
       forConnections:(NSArray *)connections;
- (BOOL)captureOutput:(QTCaptureFileOutput *)captureOutput shouldChangeOutputFileAtURL:(NSURL *)outputFileURL
       forConnections:(NSArray *)connections dueToError:(NSError *)error;
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput mustChangeOutputFileAtURL:(NSURL *)outputFileURL
       forConnections:(NSArray *)connections dueToError:(NSError *)error;
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput willFinishRecordingToOutputFileAtURL:(NSURL *)fileURL
       forConnections:(NSArray *)connections dueToError:(NSError *)error;
- (void)captureOutput:(QTCaptureFileOutput *)captureOutput didFinishRecordingToOutputFileAtURL:(NSURL *)outputFileURL
       forConnections:(NSArray *)connections dueToError:(NSError *)error;
@end

#endif
