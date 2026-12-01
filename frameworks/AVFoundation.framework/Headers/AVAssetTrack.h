/*
 * AVAssetTrack.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrackSegment.h>
#import <AVFoundation/AVAsynchronousKeyValueLoading.h>

@class AVAsset, AVAssetTrackInternal;

/* The AVAssetTrack class. */
@interface AVAssetTrack : NSObject <AVAsynchronousKeyValueLoading, NSCopying>

@property(readonly, nonatomic) AVAsset *asset;
@property(readonly, nonatomic) CMPersistentTrackID trackID;

@end

@interface AVAssetTrack (AVAssetTrackBasicPropertiesAndCharacteristics)

@property(readonly, nonatomic, getter=isEnabled) BOOL enabled;
@property(readonly, nonatomic) NSArray *formatDescriptions;
@property(readonly, nonatomic) NSString *mediaType;
@property(readonly, nonatomic, getter=isSelfContained) BOOL selfContained;
@property(readonly, nonatomic) long long totalSampleDataLength;

/* Tell if the receiver has media characteristic. */
- (BOOL)hasMediaCharacteristic:(NSString *)hasMediaCharacteristic;

@end

@interface AVAssetTrack (AVAssetTrackLanguageProperties)

@property(readonly, nonatomic) NSString *extendedLanguageTag;
@property(readonly, nonatomic) NSString *languageCode;

@end

@interface AVAssetTrack (AVAssetTrackMetadataReading)

@property(readonly, nonatomic) NSArray *availableMetadataFormats;
@property(readonly, nonatomic) NSArray *commonMetadata;

/* Metadata for format. */
- (NSArray *)metadataForFormat:(NSString *)format;

@end

@interface AVAssetTrack (AVAssetTrackPropertiesForAudibleCharacteristic)

@property(readonly, nonatomic) float preferredVolume;

@end

@interface AVAssetTrack (AVAssetTrackPropertiesForFrameBasedCharacteristic)

@property(readonly, nonatomic) float nominalFrameRate;

@end

@interface AVAssetTrack (AVAssetTrackPropertiesForVisualCharacteristic)

@property(readonly, nonatomic) CGSize naturalSize;
@property(readonly, nonatomic) CGAffineTransform preferredTransform;

@end

@interface AVAssetTrack (AVAssetTrackSegments)

@property(readonly, copy, nonatomic) NSArray *segments;

/* Sample presentation time for track time. */
- (CMTime)samplePresentationTimeForTrackTime:(CMTime)trackTime;

/* Segment for track time. */
- (AVAssetTrackSegment *)segmentForTrackTime:(CMTime)trackTime;

@end

@interface AVAssetTrack (AVAssetTrackTemporalProperties)

@property(readonly, nonatomic) float estimatedDataRate;
@property(readonly, nonatomic) CMTimeScale naturalTimeScale;
@property(readonly, nonatomic) CMTimeRange timeRange;

@end
