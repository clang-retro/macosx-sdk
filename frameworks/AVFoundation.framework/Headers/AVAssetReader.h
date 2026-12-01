/*
 * AVAssetReader.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVAssetReaderOutput.h>

@class AVAssetReaderInternal;

enum {
	AVAssetReaderStatusUnknown = 0,
	AVAssetReaderStatusReading = 1,
	AVAssetReaderStatusCompleted = 2,
	AVAssetReaderStatusFailed = 3,
	AVAssetReaderStatusCancelled = 4
};
typedef NSInteger AVAssetReaderStatus;

/* The AVAssetReader class. */
@interface AVAssetReader : NSObject
{
@private
	AVAssetReaderInternal *_priv;
}

@property(readonly, retain, nonatomic) AVAsset *asset;
@property(readonly) NSError *error;
@property(readonly, nonatomic) NSArray *outputs;
@property(readonly) AVAssetReaderStatus status;
@property(nonatomic) CMTimeRange timeRange;

/* Asset reader with asset error. */
+ (AVAssetReader *)assetReaderWithAsset:(AVAsset *)asset error:(NSError **)error;

/* Add output. */
- (void)addOutput:(AVAssetReaderOutput *)output;

/* Tell if the receiver can add output. */
- (BOOL)canAddOutput:(AVAssetReaderOutput *)addOutput;

/* Cancel reading. */
- (void)cancelReading;

/* Initialize the receiver with asset error. */
- (id)initWithAsset:(AVAsset *)asset error:(NSError **)error;

/* Start reading. */
- (BOOL)startReading;

@end
