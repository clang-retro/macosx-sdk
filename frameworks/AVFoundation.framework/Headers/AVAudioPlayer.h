/*
 * AVAudioPlayer.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@class NSData, NSDictionary, NSError, NSURL;

@protocol AVAudioPlayerDelegate;

/* The AVAudioPlayer class. */
@interface AVAudioPlayer : NSObject
{
@private
	void *_impl;
}

@property NSTimeInterval currentTime;
@property(readonly) NSData *data;
@property(assign) id<AVAudioPlayerDelegate> delegate;
@property(readonly) NSTimeInterval deviceCurrentTime;
@property(readonly) NSTimeInterval duration;
@property(getter=isMeteringEnabled) BOOL meteringEnabled;
@property(readonly) NSUInteger numberOfChannels;
@property NSInteger numberOfLoops;
@property float pan;
@property(readonly, getter=isPlaying) BOOL playing;
@property(readonly) NSDictionary *settings;
@property(readonly) NSURL *url;
@property float volume;

/* Average power for channel. */
- (float)averagePowerForChannel:(NSUInteger)channel;

/* Initialize the receiver with contents of URL error. */
- (id)initWithContentsOfURL:(NSURL *)contentsOfURL error:(NSError **)error;

/* Initialize the receiver with data error. */
- (id)initWithData:(NSData *)data error:(NSError **)error;

/* Pause. */
- (void)pause;

/* Peak power for channel. */
- (float)peakPowerForChannel:(NSUInteger)channel;

/* Play. */
- (BOOL)play;

/* Play at time. */
- (BOOL)playAtTime:(NSTimeInterval)time;

/* Prepare to play. */
- (BOOL)prepareToPlay;

/* Stop. */
- (void)stop;

/* Update meters. */
- (void)updateMeters;

@end

/* The AVAudioPlayerDelegate protocol. */
@protocol AVAudioPlayerDelegate <NSObject>

@optional

/* Audio player decode error did occur error. */
- (void)audioPlayerDecodeErrorDidOccur:(AVAudioPlayer *)audioPlayer error:(NSError *)error;

/* Audio player did finish playing successfully. */
- (void)audioPlayerDidFinishPlaying:(AVAudioPlayer *)audioPlayer successfully:(BOOL)successfully;

@end
