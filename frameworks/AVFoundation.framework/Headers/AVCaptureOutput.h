/*
 * AVCaptureOutput.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVCaptureSession.h>

@class AVCaptureAudioDataOutputInternal, AVCaptureAudioFileOutputInternal, AVCaptureAudioPreviewOutputInternal, AVCaptureFileOutputInternal, AVCaptureMovieFileOutputInternal, AVCaptureOutputInternal, AVCaptureStillImageOutputInternal, AVCaptureVideoDataOutputInternal;

@protocol AVCaptureAudioDataOutputSampleBufferDelegate, AVCaptureFileOutputDelegate, AVCaptureFileOutputRecordingDelegate, AVCaptureVideoDataOutputSampleBufferDelegate;

/* The AVCaptureOutput class. */
@interface AVCaptureOutput : NSObject
{
@private
	AVCaptureOutputInternal *_outputInternal;
}

@property(readonly, nonatomic) NSArray *connections;

/* Connection with media type. */
- (AVCaptureConnection *)connectionWithMediaType:(NSString *)mediaType;

@end

/* The AVCaptureAudioDataOutput class. */
@interface AVCaptureAudioDataOutput : AVCaptureOutput
{
@private
	AVCaptureAudioDataOutputInternal *_internal;
}

@property(copy, nonatomic) NSDictionary *audioSettings;
@property(readonly, nonatomic) dispatch_queue_t sampleBufferCallbackQueue;
@property(readonly, nonatomic) id<AVCaptureAudioDataOutputSampleBufferDelegate> sampleBufferDelegate;

/* Set sample buffer delegate queue. */
- (void)setSampleBufferDelegate:(id<AVCaptureAudioDataOutputSampleBufferDelegate>)sampleBufferDelegate queue:(dispatch_queue_t)queue;

@end

/* The AVCaptureFileOutput class. */
@interface AVCaptureFileOutput : AVCaptureOutput
{
@private
	AVCaptureFileOutputInternal *_fileOutputInternal;
}

@property(assign, nonatomic) id<AVCaptureFileOutputDelegate> delegate;
@property(nonatomic) CMTime maxRecordedDuration;
@property(nonatomic) int64_t maxRecordedFileSize;
@property(nonatomic) int64_t minFreeDiskSpaceLimit;
@property(readonly, nonatomic) NSURL *outputFileURL;
@property(readonly, nonatomic) CMTime recordedDuration;
@property(readonly, nonatomic) int64_t recordedFileSize;
@property(readonly, nonatomic, getter=isRecording) BOOL recording;
@property(readonly, nonatomic, getter=isRecordingPaused) BOOL recordingPaused;

/* Pause recording. */
- (void)pauseRecording;

/* Resume recording. */
- (void)resumeRecording;

/* Start recording to output file URL recording delegate. */
- (void)startRecordingToOutputFileURL:(NSURL *)outputFileURL recordingDelegate:(id<AVCaptureFileOutputRecordingDelegate>)recordingDelegate;

/* Stop recording. */
- (void)stopRecording;

@end

/* The AVCaptureAudioFileOutput class. */
@interface AVCaptureAudioFileOutput : AVCaptureFileOutput
{
@private
	AVCaptureAudioFileOutputInternal *_internal;
}

@property(copy, nonatomic) NSDictionary *audioSettings;
@property(copy, nonatomic) NSArray *metadata;

/* Available output file types. */
+ (NSArray *)availableOutputFileTypes;

/* Start recording to output file URL output file type recording delegate. */
- (void)startRecordingToOutputFileURL:(NSURL *)outputFileURL outputFileType:(NSString *)outputFileType recordingDelegate:(id<AVCaptureFileOutputRecordingDelegate>)recordingDelegate;

@end

/* The AVCaptureAudioPreviewOutput class. */
@interface AVCaptureAudioPreviewOutput : AVCaptureOutput
{
@private
	AVCaptureAudioPreviewOutputInternal *_internal;
}

@property(copy, nonatomic) NSString *outputDeviceUniqueID;
@property(nonatomic) float volume;

@end

/* The AVCaptureMovieFileOutput class. */
@interface AVCaptureMovieFileOutput : AVCaptureFileOutput
{
@private
	AVCaptureMovieFileOutputInternal *_internal;
}

@property(copy, nonatomic) NSArray *metadata;
@property(nonatomic) CMTime movieFragmentInterval;

/* Output settings for connection. */
- (NSDictionary *)outputSettingsForConnection:(AVCaptureConnection *)connection;

/* Set output settings for connection. */
- (void)setOutputSettings:(NSDictionary *)outputSettings forConnection:(AVCaptureConnection *)forConnection;

@end

/* The AVCaptureStillImageOutput class. */
@interface AVCaptureStillImageOutput : AVCaptureOutput
{
@private
	AVCaptureStillImageOutputInternal *_internal;
}

@property(readonly, nonatomic) NSArray *availableImageDataCodecTypes;
@property(readonly, nonatomic) NSArray *availableImageDataCVPixelFormatTypes;
@property(copy, nonatomic) NSDictionary *outputSettings;

/* Jpeg still image NS data representation. */
+ (NSData *)jpegStillImageNSDataRepresentation:(CMSampleBufferRef)jpegStillImageNSDataRepresentation;

/* Capture still image asynchronously from connection completion handler. */
- (void)captureStillImageAsynchronouslyFromConnection:(AVCaptureConnection *)connection completionHandler:(void (^)(CMSampleBufferRef, NSError *))completionHandler;

@end

/* The AVCaptureVideoDataOutput class. */
@interface AVCaptureVideoDataOutput : AVCaptureOutput
{
@private
	AVCaptureVideoDataOutputInternal *_internal;
}

@property(nonatomic) BOOL alwaysDiscardsLateVideoFrames;
@property(readonly, nonatomic) NSArray *availableVideoCodecTypes;
@property(readonly, nonatomic) NSArray *availableVideoCVPixelFormatTypes;
@property(readonly, nonatomic) dispatch_queue_t sampleBufferCallbackQueue;
@property(readonly, nonatomic) id<AVCaptureVideoDataOutputSampleBufferDelegate> sampleBufferDelegate;
@property(copy, nonatomic) NSDictionary *videoSettings;

/* Set sample buffer delegate queue. */
- (void)setSampleBufferDelegate:(id<AVCaptureVideoDataOutputSampleBufferDelegate>)sampleBufferDelegate queue:(dispatch_queue_t)queue;

@end

/* The AVCaptureAudioDataOutputSampleBufferDelegate protocol. */
@protocol AVCaptureAudioDataOutputSampleBufferDelegate <NSObject>

@optional

/* Capture output did output sample buffer from connection. */
- (void)captureOutput:(AVCaptureOutput *)captureOutput didOutputSampleBuffer:(CMSampleBufferRef)didOutputSampleBuffer fromConnection:(AVCaptureConnection *)fromConnection;

@end

/* The AVCaptureFileOutputDelegate protocol. */
@protocol AVCaptureFileOutputDelegate <NSObject>

@optional

/* Capture output did output sample buffer from connection. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput didOutputSampleBuffer:(CMSampleBufferRef)didOutputSampleBuffer fromConnection:(AVCaptureConnection *)fromConnection;

@end

/* The AVCaptureFileOutputRecordingDelegate protocol. */
@protocol AVCaptureFileOutputRecordingDelegate <NSObject>

@required

/* Capture output did finish recording to output file at URL from connections error. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput didFinishRecordingToOutputFileAtURL:(NSURL *)didFinishRecordingToOutputFileAtURL fromConnections:(NSArray *)fromConnections error:(NSError *)error;

@optional

/* Capture output did pause recording to output file at URL from connections. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput didPauseRecordingToOutputFileAtURL:(NSURL *)didPauseRecordingToOutputFileAtURL fromConnections:(NSArray *)fromConnections;

/* Capture output did resume recording to output file at URL from connections. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput didResumeRecordingToOutputFileAtURL:(NSURL *)didResumeRecordingToOutputFileAtURL fromConnections:(NSArray *)fromConnections;

/* Capture output did start recording to output file at URL from connections. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput didStartRecordingToOutputFileAtURL:(NSURL *)didStartRecordingToOutputFileAtURL fromConnections:(NSArray *)fromConnections;

/* Capture output will finish recording to output file at URL from connections error. */
- (void)captureOutput:(AVCaptureFileOutput *)captureOutput willFinishRecordingToOutputFileAtURL:(NSURL *)willFinishRecordingToOutputFileAtURL fromConnections:(NSArray *)fromConnections error:(NSError *)error;

@end

/* The AVCaptureVideoDataOutputSampleBufferDelegate protocol. */
@protocol AVCaptureVideoDataOutputSampleBufferDelegate <NSObject>

@optional

/* Capture output did drop sample buffer from connection. */
- (void)captureOutput:(AVCaptureOutput *)captureOutput didDropSampleBuffer:(CMSampleBufferRef)didDropSampleBuffer fromConnection:(AVCaptureConnection *)fromConnection;

/* Capture output did output sample buffer from connection. */
- (void)captureOutput:(AVCaptureOutput *)captureOutput didOutputSampleBuffer:(CMSampleBufferRef)didOutputSampleBuffer fromConnection:(AVCaptureConnection *)fromConnection;

@end
