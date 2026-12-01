/*
 * AVPlayerLayer.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVPlayer.h>

@class AVPlayerLayerInternal;

/* The AVPlayerLayer class. */
@interface AVPlayerLayer : CALayer
{
@protected
	AVPlayerLayerInternal *_playerLayer;
}

@property(retain, nonatomic) AVPlayer *player;
@property(readonly, nonatomic, getter=isReadyForDisplay) BOOL readyForDisplay;
@property(copy) NSString *videoGravity;

/* Player layer with player. */
+ (AVPlayerLayer *)playerLayerWithPlayer:(AVPlayer *)player;

@end
