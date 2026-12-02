/*
 * QTMovie.h: QuickTime movies: open, play, edit and save them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTTime.h>
#import <QTKit/QTTimeRange.h>

@class QTTrack, QTDataReference;

/* The pasteboard type of a movie. */
QTKIT_EXTERN NSString *const QTMoviePasteboardType;

/* The notifications of a movie. */
QTKIT_EXTERN NSString *const QTMovieEditabilityDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieEditedNotification;
QTKIT_EXTERN NSString *const QTMovieLoadStateDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieLoopModeDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieMessageStringPostedNotification;
QTKIT_EXTERN NSString *const QTMovieRateDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieSelectionDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieSizeDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieStatusStringPostedNotification;
QTKIT_EXTERN NSString *const QTMovieTimeDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieVolumeDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieDidEndNotification;
QTKIT_EXTERN NSString *const QTMovieChapterDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieChapterListDidChangeNotification;
QTKIT_EXTERN NSString *const QTMovieEnterFullScreenRequestNotification;
QTKIT_EXTERN NSString *const QTMovieExitFullScreenRequestNotification;
QTKIT_EXTERN NSString *const QTMovieCloseWindowRequestNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
QTKIT_EXTERN NSString *const QTMovieApertureModeDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The keys of the user info dictionaries of the notifications. */
QTKIT_EXTERN NSString *const QTMovieMessageNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieRateDidChangeNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieStatusFlagsNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieStatusCodeNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieStatusStringNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieTargetIDNotificationParameter;
QTKIT_EXTERN NSString *const QTMovieTargetNameNotificationParameter;

/* The keys of the attributes of -writeToFile:withAttributes:. */
QTKIT_EXTERN NSString *const QTMovieExport;
QTKIT_EXTERN NSString *const QTMovieExportType;
QTKIT_EXTERN NSString *const QTMovieFlatten;
QTKIT_EXTERN NSString *const QTMovieExportSettings;
QTKIT_EXTERN NSString *const QTMovieExportManufacturer;

/* The keys of the attributes of -addImage:forDuration:withAttributes:. */
QTKIT_EXTERN NSString *const QTAddImageCodecType;
QTKIT_EXTERN NSString *const QTAddImageCodecQuality;

/* The movie attributes. */
QTKIT_EXTERN NSString *const QTMovieActiveSegmentAttribute;
QTKIT_EXTERN NSString *const QTMovieAutoAlternatesAttribute;
QTKIT_EXTERN NSString *const QTMovieCopyrightAttribute;
QTKIT_EXTERN NSString *const QTMovieCreationTimeAttribute;
QTKIT_EXTERN NSString *const QTMovieCurrentSizeAttribute;
QTKIT_EXTERN NSString *const QTMovieCurrentTimeAttribute;
QTKIT_EXTERN NSString *const QTMovieDataSizeAttribute;
QTKIT_EXTERN NSString *const QTMovieDelegateAttribute;
QTKIT_EXTERN NSString *const QTMovieDisplayNameAttribute;
QTKIT_EXTERN NSString *const QTMovieDontInteractWithUserAttribute;
QTKIT_EXTERN NSString *const QTMovieDurationAttribute;
QTKIT_EXTERN NSString *const QTMovieEditableAttribute;
QTKIT_EXTERN NSString *const QTMovieFileNameAttribute;
QTKIT_EXTERN NSString *const QTMovieHasAudioAttribute;
QTKIT_EXTERN NSString *const QTMovieHasDurationAttribute;
QTKIT_EXTERN NSString *const QTMovieHasVideoAttribute;
QTKIT_EXTERN NSString *const QTMovieIsActiveAttribute;
QTKIT_EXTERN NSString *const QTMovieIsInteractiveAttribute;
QTKIT_EXTERN NSString *const QTMovieIsLinearAttribute;
QTKIT_EXTERN NSString *const QTMovieIsSteppableAttribute;
QTKIT_EXTERN NSString *const QTMovieLoadStateAttribute;
QTKIT_EXTERN NSString *const QTMovieLoopsAttribute;
QTKIT_EXTERN NSString *const QTMovieLoopsBackAndForthAttribute;
QTKIT_EXTERN NSString *const QTMovieModificationTimeAttribute;
QTKIT_EXTERN NSString *const QTMovieMutedAttribute;
QTKIT_EXTERN NSString *const QTMovieNaturalSizeAttribute;
QTKIT_EXTERN NSString *const QTMoviePlaysAllFramesAttribute;
QTKIT_EXTERN NSString *const QTMoviePlaysSelectionOnlyAttribute;
QTKIT_EXTERN NSString *const QTMoviePosterTimeAttribute;
QTKIT_EXTERN NSString *const QTMoviePreferredMutedAttribute;
QTKIT_EXTERN NSString *const QTMoviePreferredRateAttribute;
QTKIT_EXTERN NSString *const QTMoviePreferredVolumeAttribute;
QTKIT_EXTERN NSString *const QTMoviePreviewModeAttribute;
QTKIT_EXTERN NSString *const QTMoviePreviewRangeAttribute;
QTKIT_EXTERN NSString *const QTMovieRateAttribute;
QTKIT_EXTERN NSString *const QTMovieSelectionAttribute;
QTKIT_EXTERN NSString *const QTMovieTimeScaleAttribute;
QTKIT_EXTERN NSString *const QTMovieURLAttribute;
QTKIT_EXTERN NSString *const QTMovieVolumeAttribute;
QTKIT_EXTERN NSString *const QTMovieRateChangesPreservePitchAttribute;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
QTKIT_EXTERN NSString *const QTMovieApertureModeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieHasApertureModeDimensionsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The attributes of -initWithAttributes:error: only. */
QTKIT_EXTERN NSString *const QTMovieDataReferenceAttribute;
QTKIT_EXTERN NSString *const QTMoviePasteboardAttribute;
QTKIT_EXTERN NSString *const QTMovieDataAttribute;
QTKIT_EXTERN NSString *const QTMovieFileOffsetAttribute;
QTKIT_EXTERN NSString *const QTMovieResolveDataRefsAttribute;
QTKIT_EXTERN NSString *const QTMovieAskUnresolvedDataRefsAttribute;
QTKIT_EXTERN NSString *const QTMovieOpenAsyncOKAttribute;
QTKIT_EXTERN NSString *const QTMoviePreventExternalURLLinksAttribute;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The values of QTMovieApertureModeAttribute (10.5 and later). */
QTKIT_EXTERN NSString *const QTMovieApertureModeClassic AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieApertureModeClean AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieApertureModeProduction AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieApertureModeEncodedPixels AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the chapter dictionaries (10.5 and later). */
QTKIT_EXTERN NSString *const QTMovieChapterName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieChapterStartTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieChapterTargetTrackAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys and values of -frameImageAtTime:withAttributes:error:
 * (10.5 and later). */
QTKIT_EXTERN NSString *const QTMovieFrameImageSize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageTypeNSImage AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageTypeCGImageRef AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageTypeCIImage AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageTypeCVPixelBufferRef AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageTypeCVOpenGLTextureRef AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageOpenGLContext AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImagePixelFormat AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageRepresentationsType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageDeinterlaceFields AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageHighQuality AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieFrameImageSingleField AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The exception of the edit methods for a movie that cannot be changed. */
QTKIT_EXTERN NSString *const QTMovieUneditableException;

/* The options of +movieFileTypes:. */
typedef enum {
	QTIncludeStillImageTypes = 1 << 0,
	QTIncludeTranslatableTypes = 1 << 1,
	QTIncludeAggressiveTypes = 1 << 2,
	QTIncludeCommonTypes = 0,
	QTIncludeAllTypes = 0xffff
} QTMovieFileTypeOptions;

/* The phases of a long operation, for the delegate. */
typedef enum {
	QTMovieOperationBeginPhase = movieProgressOpen,
	QTMovieOperationUpdatePercentPhase = movieProgressUpdatePercent,
	QTMovieOperationEndPhase = movieProgressClose
} QTMovieOperationPhase;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The attributes and notification of 10.6: open the movie for playback
 * only, open it asynchronously as required, the error of a failed load,
 * and the change of the natural size. */
QTKIT_EXTERN NSString *const QTMovieOpenForPlaybackAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieOpenAsyncRequiredAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieLoadStateErrorAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QTKIT_EXTERN NSString *const QTMovieNaturalSizeDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The key of the frame image attributes for a session of many frame images. */
QTKIT_EXTERN NSString *const QTMovieFrameImageSessionMode AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The exception when an initialization purpose does not permit the operation. */
QTKIT_EXTERN NSString *const QTDisallowedForInitializationPurposeException AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

/* The values of QTMovieLoadStateAttribute. */
enum {
	QTMovieLoadStateError = -1L,
	QTMovieLoadStateLoading = 1000,
	QTMovieLoadStateLoaded = 2000,
	QTMovieLoadStatePlayable = 10000,
	QTMovieLoadStatePlaythroughOK = 20000,
	QTMovieLoadStateComplete = 100000L
};
typedef long QTMovieLoadState;

/* A movie. The reserved words give the instance size of the class on
 * Mac OS X 10.4 and 10.5 (measured). */
@interface QTMovie : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_QTMovie_reserved[20];
}
+ (BOOL)canInitWithPasteboard:(NSPasteboard *)pasteboard;
+ (BOOL)canInitWithFile:(NSString *)fileName;
+ (BOOL)canInitWithURL:(NSURL *)url;
+ (BOOL)canInitWithDataReference:(QTDataReference *)dataReference;
+ (NSArray *)movieFileTypes:(QTMovieFileTypeOptions)types;
+ (NSArray *)movieUnfilteredFileTypes;
+ (NSArray *)movieUnfilteredPasteboardTypes;
+ (id)movie;
+ (id)movieWithFile:(NSString *)fileName error:(NSError **)errorPtr;
+ (id)movieWithURL:(NSURL *)url error:(NSError **)errorPtr;
+ (id)movieWithDataReference:(QTDataReference *)dataReference error:(NSError **)errorPtr;
+ (id)movieWithPasteboard:(NSPasteboard *)pasteboard error:(NSError **)errorPtr;
+ (id)movieWithData:(NSData *)data error:(NSError **)errorPtr;
+ (id)movieWithQuickTimeMovie:(Movie)movie disposeWhenDone:(BOOL)dispose error:(NSError **)errorPtr;
+ (id)movieWithAttributes:(NSDictionary *)attributes error:(NSError **)errorPtr;
+ (id)movieNamed:(NSString *)name error:(NSError **)errorPtr;
- (id)initWithFile:(NSString *)fileName error:(NSError **)errorPtr;
- (id)initWithURL:(NSURL *)url error:(NSError **)errorPtr;
- (id)initWithDataReference:(QTDataReference *)dataReference error:(NSError **)errorPtr;
- (id)initWithPasteboard:(NSPasteboard *)pasteboard error:(NSError **)errorPtr;
- (id)initWithData:(NSData *)data error:(NSError **)errorPtr;
- (id)initWithMovie:(QTMovie *)movie timeRange:(QTTimeRange)range error:(NSError **)errorPtr;
- (id)initWithQuickTimeMovie:(Movie)movie disposeWhenDone:(BOOL)dispose error:(NSError **)errorPtr;
- (id)initWithAttributes:(NSDictionary *)attributes error:(NSError **)errorPtr;
- (QTMovie *)movieWithTimeRange:(QTTimeRange)range error:(NSError **)errorPtr;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initToWritableFile:(NSString *)filename error:(NSError **)errorPtr AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initToWritableData:(NSMutableData *)data error:(NSError **)errorPtr AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initToWritableDataReference:(QTDataReference *)dataReference error:(NSError **)errorPtr
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)invalidate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Time. */
- (QTTime)currentTime;
- (void)setCurrentTime:(QTTime)time;
- (QTTime)duration;
- (void)gotoBeginning;
- (void)gotoEnd;
- (void)gotoNextSelectionPoint;
- (void)gotoPreviousSelectionPoint;
- (void)gotoPosterTime;
- (void)stepForward;
- (void)stepBackward;

/* Playback. */
- (float)rate;
- (void)setRate:(float)rate;
- (float)volume;
- (void)setVolume:(float)volume;
- (BOOL)muted;
- (void)setMuted:(BOOL)mute;
- (void)play;
- (void)stop;

/* Attributes and tracks. */
- (NSDictionary *)movieAttributes;
- (void)setMovieAttributes:(NSDictionary *)attributes;
- (id)attributeForKey:(NSString *)attributeKey;
- (void)setAttribute:(id)value forKey:(NSString *)attributeKey;
- (NSArray *)tracks;
- (NSArray *)tracksOfMediaType:(NSString *)type;

/* Images. */
- (NSImage *)posterImage;
- (NSImage *)currentFrameImage;
- (NSImage *)frameImageAtTime:(QTTime)time;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void *)frameImageAtTime:(QTTime)time withAttributes:(NSDictionary *)attributes
                     error:(NSError **)errorPtr AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Saving. */
- (NSData *)movieFormatRepresentation;
- (BOOL)writeToFile:(NSString *)fileName withAttributes:(NSDictionary *)attributes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)writeToFile:(NSString *)fileName withAttributes:(NSDictionary *)attributes
              error:(NSError **)errorPtr AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (BOOL)canUpdateMovieFile;
- (BOOL)updateMovieFile;

/* Editing. */
- (void)replaceSelectionWithSelectionFromMovie:(id)movie;
- (void)appendSelectionFromMovie:(id)movie;
- (void)insertSegmentOfMovie:(QTMovie *)movie timeRange:(QTTimeRange)range atTime:(QTTime)time;
- (void)insertSegmentOfMovie:(QTMovie *)movie fromRange:(QTTimeRange)srcRange
               scaledToRange:(QTTimeRange)dstRange;
- (void)insertEmptySegmentAt:(QTTimeRange)range;
- (void)deleteSegment:(QTTimeRange)segment;
- (void)scaleSegment:(QTTimeRange)segment newDuration:(QTTime)newDuration;
- (void)addImage:(NSImage *)image forDuration:(QTTime)duration withAttributes:(NSDictionary *)attributes;
- (QTTime)selectionStart;
- (QTTime)selectionEnd;
- (QTTime)selectionDuration;
- (void)setSelection:(QTTimeRange)selection;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (QTTrack *)insertSegmentOfTrack:(QTTrack *)track timeRange:(QTTimeRange)range atTime:(QTTime)time
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (QTTrack *)insertSegmentOfTrack:(QTTrack *)track fromRange:(QTTimeRange)srcRange
                    scaledToRange:(QTTimeRange)dstRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeTrack:(QTTrack *)track AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The delegate and the QuickTime objects. */
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (Movie)quickTimeMovie;
- (MovieController)quickTimeMovieController;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Idle processing, threads, aperture modes and chapters (10.5 and
 * later). */
- (void)setIdling:(BOOL)state AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isIdling AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)enterQTKitOnThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)enterQTKitOnThreadDisablingThreadSafetyProtection AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)exitQTKitOnThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)attachToCurrentThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)detachFromCurrentThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)generateApertureModeDimensions AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeApertureModeDimensions AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasChapters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (long)chapterCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)chapters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)addChapters:(NSArray *)chapters withAttributes:(NSDictionary *)attributes
              error:(NSError **)errorPtr AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)removeChapters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (QTTime)startTimeOfChapter:(long)chapterIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (long)chapterIndexForTime:(QTTime)time AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The methods of the delegate of a movie. */
@interface NSObject (QTMovieDelegate)
- (BOOL)movie:(QTMovie *)movie linkToURL:(NSURL *)url;
- (BOOL)movieShouldLoadData:(id)sender;
- (BOOL)movieShouldTask:(id)movie;
- (QTMovie *)externalMovie:(NSDictionary *)dictionary;
- (BOOL)movie:(QTMovie *)movie shouldContinueOperation:(NSString *)op withPhase:(QTMovieOperationPhase)phase
    atPercent:(NSNumber *)percent withAttributes:(NSDictionary *)attributes;
@end
