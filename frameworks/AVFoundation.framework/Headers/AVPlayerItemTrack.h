/*
 * AVPlayerItemTrack.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrack.h>

@class AVPlayerImageProvider, AVPlayerItemTrackInternal;

/* The AVPlayerItemTrack class. */
@interface AVPlayerItemTrack : NSObject
{
@private
	AVPlayerItemTrackInternal *_playerItemTrack;
}

@property(readonly, nonatomic) AVAssetTrack *assetTrack;
@property(nonatomic, getter=isEnabled) BOOL enabled;

@end
