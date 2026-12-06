/*
 * AVAssetExportSession.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVAudioMix.h>
#import <AVFoundation/AVVideoComposition.h>

@class AVAssetExportSessionInternal;

enum {
	AVAssetExportSessionStatusUnknown = 0,
	AVAssetExportSessionStatusWaiting = 1,
	AVAssetExportSessionStatusExporting = 2,
	AVAssetExportSessionStatusCompleted = 3,
	AVAssetExportSessionStatusFailed = 4,
	AVAssetExportSessionStatusCancelled = 5
};
typedef NSInteger AVAssetExportSessionStatus;

AVF_EXPORT NSString *const AVAssetExportPreset1280x720;
AVF_EXPORT NSString *const AVAssetExportPreset1920x1080;
AVF_EXPORT NSString *const AVAssetExportPreset640x480;
AVF_EXPORT NSString *const AVAssetExportPreset960x540;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4A;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4V480pSD;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4V720pHD;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4VAppleTV;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4VCellular;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4VWiFi;
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4ViPod;
AVF_EXPORT NSString *const AVAssetExportPresetAppleProRes422LPCM;
AVF_EXPORT NSString *const AVAssetExportPresetPassthrough;

/* The AVAssetExportSession class. */
@interface AVAssetExportSession : NSObject
{
@private
	AVAssetExportSessionInternal *_exportSession;
}

@property(copy, nonatomic) AVAudioMix *audioMix;
@property(readonly, nonatomic) NSError *error;
@property(copy, nonatomic) NSArray *metadata;
@property(copy, nonatomic) NSString *outputFileType;
@property(copy, nonatomic) NSURL *outputURL;
@property(readonly, nonatomic) NSString *presetName;
@property(readonly, nonatomic) float progress;
@property(nonatomic) BOOL shouldOptimizeForNetworkUse;
@property(readonly, nonatomic) AVAssetExportSessionStatus status;
@property(readonly, nonatomic) NSArray *supportedFileTypes;
@property(nonatomic) CMTimeRange timeRange;
@property(copy, nonatomic) AVVideoComposition *videoComposition;

/* All export presets. */
+ (NSArray *)allExportPresets;

/* Export presets compatible with asset. */
+ (NSArray *)exportPresetsCompatibleWithAsset:(AVAsset *)asset;

/* Export session with asset preset name. */
+ (id)exportSessionWithAsset:(AVAsset *)asset presetName:(NSString *)presetName;

/* Cancel export. */
- (void)cancelExport;

/* Export asynchronously with completion handler. */
- (void)exportAsynchronouslyWithCompletionHandler:(void (^)(void))completionHandler;

/* Initialize the receiver with asset preset name. */
- (id)initWithAsset:(AVAsset *)asset presetName:(NSString *)presetName;

@end

/* The preset of 10.8. */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
AVF_EXPORT NSString *const AVAssetExportPresetAppleM4V1080pHD;
#endif
