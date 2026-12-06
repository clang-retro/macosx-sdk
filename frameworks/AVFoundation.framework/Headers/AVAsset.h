/*
 * AVAsset.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrack.h>
#import <AVFoundation/AVAsynchronousKeyValueLoading.h>
#import <AVFoundation/AVCompositionTrack.h>

@class AVAssetInternal, AVURLAssetInternal;

enum {
	AVAssetReferenceRestrictionForbidNone = 0,
	AVAssetReferenceRestrictionForbidRemoteReferenceToLocal = 1,
	AVAssetReferenceRestrictionForbidLocalReferenceToRemote = 2,
	AVAssetReferenceRestrictionForbidCrossSiteReference = 4,
	AVAssetReferenceRestrictionForbidLocalReferenceToLocal = 8,
	AVAssetReferenceRestrictionForbidAll = 65535
};
typedef NSUInteger AVAssetReferenceRestrictions;

AVF_EXPORT NSString *const AVURLAssetPreferPreciseDurationAndTimingKey;
AVF_EXPORT NSString *const AVURLAssetReferenceRestrictionsKey;

/* The AVAsset class. */
@interface AVAsset : NSObject <AVAsynchronousKeyValueLoading, NSCopying>

@property(readonly, nonatomic) CMTime duration;
@property(readonly, nonatomic) CGSize naturalSize;
@property(readonly, nonatomic) float preferredRate;
@property(readonly, nonatomic) CGAffineTransform preferredTransform;
@property(readonly, nonatomic) float preferredVolume;

/* Make a new asset with URL. */
+ (id)assetWithURL:(NSURL *)URL;

/* Cancel loading. */
- (void)cancelLoading;

@end

@interface AVAsset (AVAssetAsynchronousLoading)

@property(readonly, nonatomic) BOOL providesPreciseDurationAndTiming;

@end

@interface AVAsset (AVAssetChapterInspection)

@property(readonly) NSArray *availableChapterLocales;

/* Chapter metadata groups with title locale containing items with common keys. */
- (NSArray *)chapterMetadataGroupsWithTitleLocale:(NSLocale *)titleLocale containingItemsWithCommonKeys:(NSArray *)containingItemsWithCommonKeys;

@end

@interface AVAsset (AVAssetMetadataReading)

@property(readonly, nonatomic) NSArray *availableMetadataFormats;
@property(readonly, nonatomic) NSArray *commonMetadata;
@property(readonly, nonatomic) NSString *lyrics;

/* Metadata for format. */
- (NSArray *)metadataForFormat:(NSString *)format;

@end

@interface AVAsset (AVAssetProtectedContent)

@property(readonly, nonatomic) BOOL hasProtectedContent;

@end

@interface AVAsset (AVAssetReferenceRestrictions)

@property(readonly, nonatomic) AVAssetReferenceRestrictions referenceRestrictions;

@end

@interface AVAsset (AVAssetTrackInspection)

@property(readonly, nonatomic) NSArray *tracks;

/* Tracks with media characteristic. */
- (NSArray *)tracksWithMediaCharacteristic:(NSString *)mediaCharacteristic;

/* Tracks with media type. */
- (NSArray *)tracksWithMediaType:(NSString *)mediaType;

/* Track with track ID. */
- (AVAssetTrack *)trackWithTrackID:(CMPersistentTrackID)trackID;

@end

@interface AVAsset (AVAssetUsability)

@property(readonly, nonatomic, getter=isComposable) BOOL composable;
@property(readonly, nonatomic, getter=isExportable) BOOL exportable;
@property(readonly, nonatomic, getter=isPlayable) BOOL playable;
@property(readonly, nonatomic, getter=isReadable) BOOL readable;

@end

/* The AVURLAsset class. */
@interface AVURLAsset : AVAsset
{
@private
	AVURLAssetInternal *_asset;
}

@property(readonly, copy, nonatomic) NSURL *URL;

/* Audiovisual MIME types. */
+ (NSArray *)audiovisualMIMETypes;

/* Audiovisual types. */
+ (NSArray *)audiovisualTypes;

/* Tell if the receiver is playable extended MIME type. */
+ (BOOL)isPlayableExtendedMIMEType:(NSString *)playableExtendedMIMEType;

/* URL asset with URL options. */
+ (AVURLAsset *)URLAssetWithURL:(NSURL *)URL options:(NSDictionary *)options;

/* Initialize the receiver with URL options. */
- (id)initWithURL:(NSURL *)URL options:(NSDictionary *)options;

@end

@interface AVURLAsset (AVAssetCompositionUtility)


/* Compatible track for composition track. */
- (AVAssetTrack *)compatibleTrackForCompositionTrack:(AVCompositionTrack *)compositionTrack;

@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class AVMediaSelectionGroup;

@interface AVAsset (AVAssetMediaSelection)
/* The characteristics of the media selection groups of the asset. */
@property(nonatomic, readonly) NSArray *availableMediaCharacteristicsWithMediaSelectionOptions;
/* Return the media selection group for MEDIACHARACTERISTIC, or nil. */
- (AVMediaSelectionGroup *)mediaSelectionGroupForMediaCharacteristic:(NSString *)mediaCharacteristic;
@end
#endif
