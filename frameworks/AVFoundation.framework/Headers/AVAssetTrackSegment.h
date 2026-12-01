/*
 * AVAssetTrackSegment.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

/* The AVAssetTrackSegment class. */
@interface AVAssetTrackSegment : NSObject
{
@private
	CMTimeMapping _timeMapping;
}

@property(readonly, nonatomic, getter=isEmpty) BOOL empty;
@property(readonly, nonatomic) CMTimeMapping timeMapping;

@end
