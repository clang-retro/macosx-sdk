/*
 * AVAssetWriter.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetWriterInput.h>

@class AVAssetWriterInternal;

enum {
	AVAssetWriterStatusUnknown = 0,
	AVAssetWriterStatusWriting = 1,
	AVAssetWriterStatusCompleted = 2,
	AVAssetWriterStatusFailed = 3,
	AVAssetWriterStatusCancelled = 4
};
typedef NSInteger AVAssetWriterStatus;

/* The AVAssetWriter class. */
@interface AVAssetWriter : NSObject

@property(readonly, nonatomic) NSArray *availableMediaTypes;
@property(readonly) NSError *error;
@property(readonly, nonatomic) NSArray *inputs;
@property(copy, nonatomic) NSArray *metadata;
@property(readonly, copy, nonatomic) NSString *outputFileType;
@property(readonly, copy, nonatomic) NSURL *outputURL;
@property(readonly) AVAssetWriterStatus status;

/* Asset writer with URL file type error. */
+ (AVAssetWriter *)assetWriterWithURL:(NSURL *)URL fileType:(NSString *)fileType error:(NSError **)error;

/* Add input. */
- (void)addInput:(AVAssetWriterInput *)input;

/* Tell if the receiver can add input. */
- (BOOL)canAddInput:(AVAssetWriterInput *)addInput;

/* Tell if the receiver can apply output settings for media type. */
- (BOOL)canApplyOutputSettings:(NSDictionary *)applyOutputSettings forMediaType:(NSString *)forMediaType;

/* Cancel writing. */
- (void)cancelWriting;

/* End session at source time. */
- (void)endSessionAtSourceTime:(CMTime)sourceTime;

/* Finish writing. */
- (BOOL)finishWriting;

/* Initialize the receiver with URL file type error. */
- (id)initWithURL:(NSURL *)URL fileType:(NSString *)fileType error:(NSError **)error;

/* Start session at source time. */
- (void)startSessionAtSourceTime:(CMTime)sourceTime;

/* Start writing. */
- (BOOL)startWriting;

@end

@interface AVAssetWriter (AVAssetWriterFileTypeSpecificProperties)

@property(nonatomic) CMTime movieFragmentInterval;
@property(nonatomic) CMTimeScale movieTimeScale;
@property(nonatomic) BOOL shouldOptimizeForNetworkUse;

@end
