/*
 * AVTimedMetadataGroup.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@class AVMutableTimedMetadataGroupInternal, AVTimedMetadataGroupInternal;

/* The AVTimedMetadataGroup class. */
@interface AVTimedMetadataGroup : NSObject <NSCopying>
{
@protected
	AVTimedMetadataGroupInternal *_priv;
}

@property(readonly, copy) NSArray *items;
@property(readonly) CMTimeRange timeRange;

/* Initialize the receiver with items time range. */
- (id)initWithItems:(NSArray *)items timeRange:(CMTimeRange)timeRange;

@end

/* The AVMutableTimedMetadataGroup class. */
@interface AVMutableTimedMetadataGroup : AVTimedMetadataGroup
{
@protected
	AVMutableTimedMetadataGroupInternal *_mutablePriv;
}

@property(copy) NSArray *items;
@property CMTimeRange timeRange;

@end
