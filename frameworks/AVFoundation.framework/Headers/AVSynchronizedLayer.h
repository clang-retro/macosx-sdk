/*
 * AVSynchronizedLayer.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVPlayerItem.h>

@class AVSynchronizedLayerInternal;

/* The AVSynchronizedLayer class. */
@interface AVSynchronizedLayer : CALayer
{
@protected
	AVSynchronizedLayerInternal *_syncLayer;
}

@property(retain, nonatomic) AVPlayerItem *playerItem;

/* Synchronized layer with player item. */
+ (AVSynchronizedLayer *)synchronizedLayerWithPlayerItem:(AVPlayerItem *)playerItem;

@end
