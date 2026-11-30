/*
 * QCComposition.h: a composition, its attributes and protocols, and the standard keys of its inputs and outputs (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzComposer/QCCompositionRenderer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The categories of compositions. */
extern NSString * const QCCompositionCategoryDistortion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionCategoryStylize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionCategoryUtility AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The standard inputs. */
extern NSString * const QCCompositionInputImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputSourceImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputDestinationImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputRSSFeedURLKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputRSSArticleDurationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputPreviewModeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputXKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputYKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputScreenImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputAudioPeakKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputAudioSpectrumKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputTrackPositionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputTrackInfoKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputTrackSignalKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputPrimaryColorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputSecondaryColorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionInputPaceKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The standard outputs. */
extern NSString * const QCCompositionOutputImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionOutputWebPageURLKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The protocols of compositions. */
extern NSString * const QCCompositionProtocolGraphicAnimation AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionProtocolGraphicTransition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionProtocolImageFilter AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionProtocolScreenSaver AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionProtocolRSSVisualizer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionProtocolMusicVisualizer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

@interface QCComposition : NSObject <NSCopying>
{
@private
	void *_private;
	void *_retro_QCComposition_reserved[8];
}
+ (QCComposition *)compositionWithFile:(NSString *)path;
+ (QCComposition *)compositionWithData:(NSData *)data;
- (NSArray *)protocols;
- (NSDictionary *)attributes;
- (NSArray *)inputKeys;
- (NSArray *)outputKeys;
- (NSString *)identifier;
@end

/* The notification that the repository changed. */
extern NSString * const QCCompositionRepositoryDidUpdateNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The compositions installed on the system. */
@interface QCCompositionRepository : NSObject
{
@private
	void *_private[4];
	void *_retro_QCCompositionRepository_reserved[12];
}
+ (QCCompositionRepository *)sharedCompositionRepository;
- (QCComposition *)compositionWithIdentifier:(NSString *)identifier;
- (NSArray *)compositionsWithProtocols:(NSArray *)protocols andAttributes:(NSDictionary *)attributes;
- (NSArray *)allCompositions;
@end
#endif
