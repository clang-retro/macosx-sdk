/*
 * AVAudioRecorder.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@protocol AVAudioRecorderDelegate;

/* The AVAudioRecorder class. */
@interface AVAudioRecorder : NSObject
{
@private
	void *_impl;
}

@property(readonly) NSTimeInterval currentTime;
@property(assign) id<AVAudioRecorderDelegate> delegate;
@property(getter=isMeteringEnabled) BOOL meteringEnabled;
@property(readonly, getter=isRecording) BOOL recording;
@property(readonly) NSDictionary *settings;
@property(readonly) NSURL *url;

/* Average power for channel. */
- (float)averagePowerForChannel:(NSUInteger)channel;

/* Delete recording. */
- (BOOL)deleteRecording;

/* Initialize the receiver with URL settings error. */
- (id)initWithURL:(NSURL *)URL settings:(NSDictionary *)settings error:(NSError **)error;

/* Pause. */
- (void)pause;

/* Peak power for channel. */
- (float)peakPowerForChannel:(NSUInteger)channel;

/* Prepare to record. */
- (BOOL)prepareToRecord;

/* Record. */
- (BOOL)record;

/* Record for duration. */
- (BOOL)recordForDuration:(NSTimeInterval)duration;

/* Stop. */
- (void)stop;

/* Update meters. */
- (void)updateMeters;

@end

/* The AVAudioRecorderDelegate protocol. */
@protocol AVAudioRecorderDelegate <NSObject>

@optional

/* Audio recorder did finish recording successfully. */
- (void)audioRecorderDidFinishRecording:(AVAudioRecorder *)audioRecorder successfully:(BOOL)successfully;

/* Audio recorder encode error did occur error. */
- (void)audioRecorderEncodeErrorDidOccur:(AVAudioRecorder *)audioRecorder error:(NSError *)error;

@end
