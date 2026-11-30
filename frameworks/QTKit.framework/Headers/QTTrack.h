/*
 * QTTrack.h: the tracks of a QuickTime movie.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTTime.h>
#import <QTKit/QTTimeRange.h>

@class QTMovie, QTMedia;

/* The track attributes. */
QTKIT_EXTERN NSString *const QTTrackBoundsAttribute;
QTKIT_EXTERN NSString *const QTTrackCreationTimeAttribute;
QTKIT_EXTERN NSString *const QTTrackDimensionsAttribute;
QTKIT_EXTERN NSString *const QTTrackDisplayNameAttribute;
QTKIT_EXTERN NSString *const QTTrackEnabledAttribute;
QTKIT_EXTERN NSString *const QTTrackHasAudioAttribute;
QTKIT_EXTERN NSString *const QTTrackIDAttribute;
QTKIT_EXTERN NSString *const QTTrackIsVisualAttribute;
QTKIT_EXTERN NSString *const QTTrackLayerAttribute;
QTKIT_EXTERN NSString *const QTTrackMediaTypeAttribute;
QTKIT_EXTERN NSString *const QTTrackModificationTimeAttribute;
QTKIT_EXTERN NSString *const QTTrackRangeAttribute;
QTKIT_EXTERN NSString *const QTTrackTimeScaleAttribute;
QTKIT_EXTERN NSString *const QTTrackUsageInMovieAttribute;
QTKIT_EXTERN NSString *const QTTrackUsageInPosterAttribute;
QTKIT_EXTERN NSString *const QTTrackUsageInPreviewAttribute;
QTKIT_EXTERN NSString *const QTTrackVolumeAttribute;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
QTKIT_EXTERN NSString *const QTTrackFormatSummaryAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTTrackIsChapterTrackAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTTrackHasApertureModeDimensionsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* A track. The size of the instance variables was not measured on a
 * real system: do not make subclasses. */
@interface QTTrack : NSObject {
@private
	void *_retro_QTTrack_reserved[4];
}
+ (id)trackWithQuickTimeTrack:(Track)track error:(NSError **)errorPtr;
- (id)initWithQuickTimeTrack:(Track)track error:(NSError **)errorPtr;
- (QTMovie *)movie;
- (QTMedia *)media;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)enabled;
- (float)volume;
- (void)setVolume:(float)volume;
- (NSDictionary *)trackAttributes;
- (void)setTrackAttributes:(NSDictionary *)attributes;
- (id)attributeForKey:(NSString *)attributeKey;
- (void)setAttribute:(id)value forKey:(NSString *)attributeKey;
- (Track)quickTimeTrack;
- (void)insertSegmentOfTrack:(QTTrack *)track timeRange:(QTTimeRange)range atTime:(QTTime)time;
- (void)insertSegmentOfTrack:(QTTrack *)track fromRange:(QTTimeRange)srcRange
               scaledToRange:(QTTimeRange)dstRange;
- (void)insertEmptySegmentAt:(QTTimeRange)range;
- (void)deleteSegment:(QTTimeRange)segment;
- (void)scaleSegment:(QTTimeRange)segment newDuration:(QTTime)newDuration;
- (void)addImage:(NSImage *)image forDuration:(QTTime)duration withAttributes:(NSDictionary *)attributes;
@end
