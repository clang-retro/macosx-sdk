/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/Movies*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MOVIES__
#define __MOVIES__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <QuickTime/ImageCompression.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TrackRecord TrackRecord;
typedef struct MediaRecord MediaRecord;
typedef struct UserDataRecord UserDataRecord;
typedef struct TrackEditStateRecord TrackEditStateRecord;
typedef struct MovieEditStateRecord MovieEditStateRecord;
typedef struct SampleDescription SampleDescription;
typedef struct SoundDescription SoundDescription;
typedef struct TextDescription TextDescription;
typedef struct Int64 Int64;
typedef struct CallBackRecord CallBackRecord;
typedef struct QTCallBackHeader QTCallBackHeader;

extern OSErr EnterMovies(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ExitMovies(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoviesTask(Movie movie, SInt32 maxmillisecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PrerollMovie(Movie movie, TimeValue time, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieActive(Movie movie, Boolean active) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StartMovie(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StopMovie(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GoToBeginningOfMovie(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieGWorld(Movie movie, CGrafPtr cgrafp, GDHandle gdh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateMovie(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMovie(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMovieVolume(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseMovieFile(SInt16 refnum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMovieDone(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieFromFile(Movie *moviep, SInt16 refnum, SInt16 *residp, StringPtr resnamep, SInt16 flags, Boolean *datarefwaschangedp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetMoviePreferredRate(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieBox(Movie movie, Rect *boxp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieBox(Movie movie, const Rect *boxp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance NewMovieController(Movie movie, const Rect *mrectp, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMovieController(ComponentInstance cntrller) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenMovieFile(const FSSpec *filespecp, SInt16 *refnump, UInt8 perm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct TrackRecord {
    SInt32 data[1];
};

typedef TrackRecord *Track;

struct MediaRecord {
    SInt32 data[1];
};

typedef MediaRecord *Media;

struct UserDataRecord {
    SInt32 data[1];
};

typedef UserDataRecord *UserData;

struct TrackEditStateRecord {
    SInt32 data[1];
};

typedef TrackEditStateRecord *TrackEditState;

struct MovieEditStateRecord {
    SInt32 data[1];
};

typedef MovieEditStateRecord *MovieEditState;

struct SampleDescription {
    SInt32 descSize;
    SInt32 dataFormat;
    SInt32 resvd1;
    SInt16 resvd2;
    SInt16 dataRefIndex;
};

typedef SampleDescription *SampleDescriptionPtr;

typedef SampleDescription **SampleDescriptionHandle;

struct SoundDescription {
    SInt32 descSize;
    SInt32 dataFormat;
    SInt32 resvd1;
    SInt16 resvd2;
    SInt16 dataRefIndex;
    SInt16 version;
    SInt16 revlevel;
    SInt32 vendor;
    SInt16 numChannels;
    SInt16 sampleSize;
    SInt16 compressionID;
    SInt16 packetSize;
    Fixed sampleRate;
};

typedef SoundDescription *SoundDescriptionPtr;

typedef SoundDescription **SoundDescriptionHandle;

struct TextDescription {
    SInt32 size;
    SInt32 type;
    SInt32 resvd1;
    SInt32 resvd2;
    SInt32 displayFlags;
    SInt32 textJustification;
    RGBColor bgColor;
    Rect defaultTextBox;
    ScrpSTElement defaultStyle;
};

typedef TextDescription *TextDescriptionPtr;

typedef TextDescription **TextDescriptionHandle;

enum {
    dfDontDisplay = 1,
    dfDontAutoScale = 2,
    dfClipToTextBox = 4,
    dfUseMovieBGColor = 8,
    dfShrinkTextBoxToFit = 16,
    dfScrollIn = 32,
    dfScrollOut = 64,
    dfHorizScroll = 128,
    dfReverseScroll = 256,
};

enum {
    movieProgressOpen = 0,
    movieProgressUpdatePercent = 1,
    movieProgressClose = 2,
};

enum {
    progressOpFlatten = 1,
    progressOpInsertTrackSegment = 2,
    progressOpInsertMovieSegment = 3,
    progressOpPaste = 4,
    progressOpAddMovieSelection = 5,
    progressOpCopy = 6,
    progressOpCut = 7,
    progressOpLoadMovieIntoRam = 8,
    progressOpLoadTrackIntoRam = 9,
    progressOpLoadMediaIntoRam = 10,
    progressOpImportMovie = 11,
    progressOpExportMovie = 12,
};

enum {
    mediaQualityDraft = 0,
    mediaQualityNormal = 64,
    mediaQualityBetter = 128,
    mediaQualityBest = 192,
};

typedef OSErr (*MovieRgnCoverProcPtr)(Movie, RgnHandle, SInt32);
typedef MovieRgnCoverProcPtr MovieRgnCoverUPP;
extern MovieRgnCoverUPP NewMovieRgnCoverUPP(MovieRgnCoverProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieRgnCoverUPP(MovieRgnCoverUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieRgnCoverUPP(Movie, RgnHandle, SInt32, MovieRgnCoverUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MovieRgnCoverProcPtr MovieRgnCoverProc;

typedef OSErr (*MovieProgressProcPtr)(Movie, SInt16, SInt16, Fixed, SInt32);
typedef MovieProgressProcPtr MovieProgressUPP;
extern MovieProgressUPP NewMovieProgressUPP(MovieProgressProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieProgressUPP(MovieProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieProgressUPP(Movie, SInt16, SInt16, Fixed, SInt32, MovieProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance MediaHandler;

typedef ComponentInstance DataHandler;

typedef Component MediaHandlerComponent;

typedef Component DataHandlerComponent;

typedef ComponentResult HandlerError;

struct Int64 {
    SInt32 hi;
    SInt32 lo;
};

enum {
    loopTimeBase = 1,
    palindromeLoopTimeBase = 2,
};

typedef UInt32 TimeBaseFlags;

struct CallBackRecord {
    SInt32 data[1];
};

typedef CallBackRecord *QTCallBack;

enum {
    triggerTimeFwd = 1,
    triggerTimeBwd = 2,
    triggerTimeEither = 3,
    triggerRateLT = 4,
    triggerRateGT = 8,
    triggerRateEqual = 16,
    triggerRateLTE = 20,
    triggerRateGTE = 24,
    triggerRateNotEqual = 28,
    triggerRateChange = 0,
    triggerAtStart = 1,
    triggerAtStop = 2,
};

typedef UInt16 QTCallBackFlags;

enum {
    timeBaseBeforeStartTime = 1,
    timeBaseAfterStopTime = 2,
};

typedef UInt32 TimeBaseStatus;

enum {
    callBackAtTime = 1,
    callBackAtRate = 2,
    callBackAtTimeJump = 3,
    callBackAtExtremes = 4,
    callBackAtInterrupt = 32768,
};

typedef UInt16 QTCallBackType;

typedef void (*QTCallBackProcPtr)(QTCallBack, SInt32);
typedef QTCallBackProcPtr QTCallBackUPP;
extern QTCallBackUPP NewQTCallBackUPP(QTCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTCallBackUPP(QTCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQTCallBackUPP(QTCallBack, SInt32, QTCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef QTCallBackProcPtr QTCallBackProc;

enum {
    qtcbNeedsRateChanges = 1,
    qtcbNeedsTimeChanges = 2,
    qtcbNeedsStartStopChanges = 4,
};

struct QTCallBackHeader {
    SInt32 callBackFlags;
    SInt32 reserved1;
    char qtPrivate[40];
};

enum {
    keepInRam = 1,
    unkeepInRam = 2,
    flushFromRam = 4,
    loadForwardTrackEdits = 8,
    loadBackwardTrackEdits = 16,
};

typedef Boolean (*MoviePreviewCallOutProcPtr)(SInt32);
typedef MoviePreviewCallOutProcPtr MoviePreviewCallOutUPP;
extern MoviePreviewCallOutUPP NewMoviePreviewCallOutUPP(MoviePreviewCallOutProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMoviePreviewCallOutUPP(MoviePreviewCallOutUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeMoviePreviewCallOutUPP(SInt32, MoviePreviewCallOutUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MoviePreviewCallOutProcPtr MoviePreviewCallOutProc;

enum {
    newMovieActive = 1,
    newMovieDontResolveDataRefs = 2,
    newMovieDontAskUnresolvedDataRefs = 4,
    newMovieDontAutoAlternates = 8,
};

enum {
    trackUsageInMovie = 2,
    trackUsageInPreview = 4,
    trackUsageInPoster = 8,
};

enum {
    mediaSampleNotSync = 1,
    mediaSampleShadowSync = 2,
};

enum {
    pasteInParallel = 1,
};

enum {
    nextTimeMediaSample = 1,
    nextTimeMediaEdit = 2,
    nextTimeTrackEdit = 4,
    nextTimeSyncSample = 8,
    nextTimeEdgeOK = 16384,
    nextTimeIgnoreActiveSegment = 32768,
};

typedef UInt16 nextTimeFlagsEnum;

enum {
    createMovieFileDeleteCurFile = -2147483648,
    createMovieFileDontCreateMovie = 1073741824,
    createMovieFileDontOpenFile = 536870912,
};

typedef UInt32 createMovieFileFlagsEnum;

enum {
    flattenAddMovieToDataFork = 1,
    flattenActiveTracksOnly = 4,
    flattenDontInterleaveFlatten = 8,
};

typedef UInt32 movieFlattenFlagsEnum;

enum {
    movieInDataForkResID = -1,
};

enum {
    mcTopLeftMovie = 1,
    mcScaleMovieToFit = 2,
    mcWithBadge = 4,
    mcNotVisible = 8,
    mcWithFrame = 16,
};

enum {
    movieScrapDontZeroScrap = 1,
    movieScrapOnlyPutMovie = 2,
};

enum {
    dataRefSelfReference = 1,
    dataRefWasNotResolved = 2,
};

typedef UInt32 dataRefAttributesFlags;

enum {
    hintsScrubMode = 1,
    hintsAllowInterlace = 64,
};

typedef UInt32 playHintsEnum;

enum {
    mediaHandlerFlagGenericClient = 1,
};

typedef UInt32 mediaHandlerFlagsEnum;

typedef void (*ErrorProcPtr)(OSErr, SInt32);
typedef ErrorProcPtr ErrorUPP;

extern OSErr GetMoviesError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClearMoviesStickyError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMoviesStickyError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviesErrorProc(ErrorProcPtr errProc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr LoadMovieIntoRam(Movie theMovie, TimeValue time, TimeValue duration, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr LoadTrackIntoRam(Track theTrack, TimeValue time, TimeValue duration, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr LoadMediaIntoRam(Media theMedia, TimeValue time, TimeValue duration, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetMovieActive(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GoToEndOfMovie(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetMoviePreviewMode(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePreviewMode(Movie theMovie, Boolean usePreview) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowMoviePoster(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PlayMoviePreview(Movie theMovie, MoviePreviewCallOutProc callOutProc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeBase GetMovieTimeBase(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieMasterTimeBase(Movie theMovie, TimeBase tb, const TimeRecord *slaveZero) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieMasterClock(Movie theMovie, Component clockMeister, const TimeRecord *slaveZero) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieGWorld(Movie theMovie, CGrafPtr *port, GDHandle *gdh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle GetMoviePict(Movie theMovie, TimeValue time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle GetTrackPict(Track theTrack, TimeValue time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle GetMoviePosterPict(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetMovieDisplayClipRgn(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieDisplayClipRgn(Movie theMovie, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetMovieClipRgn(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieClipRgn(Movie theMovie, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackClipRgn(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackClipRgn(Track theTrack, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetMovieDisplayBoundsRgn(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackDisplayBoundsRgn(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetMovieBoundsRgn(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackMovieBoundsRgn(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackBoundsRgn(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixMapHandle GetTrackMatte(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackMatte(Track theTrack, PixMapHandle theMatte) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMatte(PixMapHandle theMatte) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie NewMovie(SInt32 newMovieFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutMovieIntoHandle(Movie theMovie, Handle publicMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutMovieIntoDataFork(Movie theMovie, SInt16 fRefNum, SInt32 offset, SInt32 maxSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetMovieCreationTime(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetMovieModificationTime(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeScale GetMovieTimeScale(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieTimeScale(Movie theMovie, TimeScale timeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetMovieDuration(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetMovieRate(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieRate(Movie theMovie, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePreferredRate(Movie theMovie, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMoviePreferredVolume(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePreferredVolume(Movie theMovie, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieVolume(Movie theMovie, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieMatrix(Movie theMovie, MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieMatrix(Movie theMovie, const MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMoviePreviewTime(Movie theMovie, TimeValue *previewTime, TimeValue *previewDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePreviewTime(Movie theMovie, TimeValue previewTime, TimeValue previewDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetMoviePosterTime(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePosterTime(Movie theMovie, TimeValue posterTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieSelection(Movie theMovie, TimeValue *selectionTime, TimeValue *selectionDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieSelection(Movie theMovie, TimeValue selectionTime, TimeValue selectionDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieActiveSegment(Movie theMovie, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieActiveSegment(Movie theMovie, TimeValue *startTime, TimeValue *duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetMovieTime(Movie theMovie, TimeRecord *currentTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieTime(Movie theMovie, const TimeRecord *newtime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieTimeValue(Movie theMovie, TimeValue newtime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UserData GetMovieUserData(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMovieTrackCount(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetMovieTrack(Movie theMovie, SInt32 trackID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetMovieIndTrack(Movie theMovie, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetTrackID(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie GetTrackMovie(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track NewMovieTrack(Movie theMovie, Fixed width, Fixed height, SInt16 trackVolume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMovieTrack(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetTrackCreationTime(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetTrackModificationTime(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetTrackEnabled(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackEnabled(Track theTrack, Boolean isEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetTrackUsage(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackUsage(Track theTrack, SInt32 usage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetTrackDuration(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetTrackOffset(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackOffset(Track theTrack, TimeValue movieOffsetTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetTrackLayer(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackLayer(Track theTrack, SInt16 layer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetTrackAlternate(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackAlternate(Track theTrack, Track alternateT) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetAutoTrackAlternatesEnabled(Movie theMovie, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SelectMovieAlternates(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetTrackVolume(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackVolume(Track theTrack, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetTrackMatrix(Track theTrack, MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackMatrix(Track theTrack, const MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetTrackDimensions(Track theTrack, Fixed *width, Fixed *height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackDimensions(Track theTrack, Fixed width, Fixed height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UserData GetTrackUserData(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Media NewTrackMedia(Track theTrack, OSType mediaType, TimeScale timeScale, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeTrackMedia(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Media GetTrackMedia(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetMediaTrack(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetMediaCreationTime(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetMediaModificationTime(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeScale GetMediaTimeScale(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMediaTimeScale(Media theMedia, TimeScale timeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetMediaDuration(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMediaLanguage(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMediaLanguage(Media theMedia, SInt16 language) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMediaQuality(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMediaQuality(Media theMedia, SInt16 quality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMediaHandlerDescription(Media theMedia, OSType *mediaType, UInt8 *creatorName, OSType *creatorManufacturer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UserData GetMediaUserData(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MediaHandler GetMediaHandler(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaHandler(Media theMedia, MediaHandlerComponent mH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr BeginMediaEdits(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr EndMediaEdits(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMediaDataHandlerDescription(Media theMedia, SInt16 index, OSType *dhType, UInt8 *creatorName, OSType *creatorManufacturer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataHandler GetMediaDataHandler(Media theMedia, SInt16 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaDataHandler(Media theMedia, SInt16 index, DataHandlerComponent dataHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMediaSampleDescriptionCount(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMediaSampleDescription(Media theMedia, SInt32 index, SampleDescriptionHandle descH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaSampleDescription(Media theMedia, SInt32 index, SampleDescriptionHandle descH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMediaSampleCount(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SampleNumToMediaTime(Media theMedia, SInt32 logicalSampleNum, TimeValue *sampleTime, TimeValue *sampleDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MediaTimeToSampleNum(Media theMedia, TimeValue time, SInt32 *sampleNum, TimeValue *sampleTime, TimeValue *sampleDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMediaSample(Media theMedia, Handle dataIn, SInt32 inOffset, UInt32 size, TimeValue durationPerSample, SampleDescriptionHandle sampleDescriptionH, SInt32 numberOfSamples, SInt16 sampleFlags, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMediaSampleReference(Media theMedia, SInt32 dataOffset, UInt32 size, TimeValue durationPerSample, SampleDescriptionHandle sampleDescriptionH, SInt32 numberOfSamples, SInt16 sampleFlags, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaSample(Media theMedia, Handle dataOut, SInt32 maxSizeToGrow, SInt32 *size, TimeValue time, TimeValue *sampleTime, TimeValue *durationPerSample, SampleDescriptionHandle sampleDescriptionH, SInt32 *sampleDescriptionIndex, SInt32 maxNumberOfSamples, SInt32 *numberOfSamples, SInt16 *sampleFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaSampleReference(Media theMedia, SInt32 *dataOffset, SInt32 *size, TimeValue time, TimeValue *sampleTime, TimeValue *durationPerSample, SampleDescriptionHandle sampleDescriptionH, SInt32 *sampleDescriptionIndex, SInt32 maxNumberOfSamples, SInt32 *numberOfSamples, SInt16 *sampleFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaShadowSync(Media theMedia, SInt32 frameDiffSampleNum, SInt32 syncSampleNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaShadowSync(Media theMedia, SInt32 frameDiffSampleNum, SInt32 *syncSampleNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InsertMediaIntoTrack(Track theTrack, TimeValue trackStart, TimeValue mediaTime, TimeValue mediaDuration, Fixed mediaRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InsertTrackSegment(Track srcTrack, Track dstTrack, TimeValue srcIn, TimeValue srcDuration, TimeValue dstIn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InsertMovieSegment(Movie srcMovie, Movie dstMovie, TimeValue srcIn, TimeValue srcDuration, TimeValue dstIn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InsertEmptyTrackSegment(Track dstTrack, TimeValue dstIn, TimeValue dstDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InsertEmptyMovieSegment(Movie dstMovie, TimeValue dstIn, TimeValue dstDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteTrackSegment(Track theTrack, TimeValue in, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteMovieSegment(Movie theMovie, TimeValue in, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ScaleTrackSegment(Track theTrack, TimeValue in, TimeValue oldDuration, TimeValue newDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ScaleMovieSegment(Movie theMovie, TimeValue in, TimeValue oldDuration, TimeValue newDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie CutMovieSelection(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie CopyMovieSelection(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PasteMovieSelection(Movie theMovie, Movie src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddMovieSelection(Movie theMovie, Movie src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClearMovieSelection(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PasteHandleIntoMovie(Handle h, OSType handleType, Movie theMovie, SInt32 flags, ComponentInstance userComp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutMovieIntoTypedHandle(Movie theMovie, Track targetTrack, OSType handleType, Handle publicMovie, TimeValue start, TimeValue dur, SInt32 flags, ComponentInstance userComp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component IsScrapMovie(Track targetTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CopyTrackSettings(Track srcTrack, Track dstTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CopyMovieSettings(Movie srcMovie, Movie dstMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MovieEditState NewMovieEditState(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UseMovieEditState(Movie theMovie, MovieEditState toState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeMovieEditState(MovieEditState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TrackEditState NewTrackEditState(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UseTrackEditState(Track theTrack, TrackEditState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeTrackEditState(TrackEditState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ConvertFileToMovieFile(const FSSpec *inputFile, const FSSpec *outputFile, OSType creator, ScriptCode scriptTag, SInt16 *resID, SInt32 flags, ComponentInstance userComp, MovieProgressProcPtr proc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ConvertMovieToFile(Movie theMovie, Track onlyTrack, const FSSpec *outputFile, OSType fileType, OSType creator, ScriptCode scriptTag, SInt16 *resID, SInt32 flags, ComponentInstance userComp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue TrackTimeToMediaTime(TimeValue value, Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetTrackEditRate(Track theTrack, TimeValue atTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMovieDataSize(Movie theMovie, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetTrackDataSize(Track theTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMediaDataSize(Media theMedia, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInMovie(Movie theMovie, Point pt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInTrack(Track theTrack, Point pt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieLanguage(Movie theMovie, SInt32 language) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetUserData(UserData theUserData, Handle data, OSType udType, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddUserData(UserData theUserData, Handle data, OSType udType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveUserData(UserData theUserData, OSType udType, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CountUserDataType(UserData theUserData, OSType udType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetNextUserDataType(UserData theUserData, OSType udType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetUserDataItem(UserData theUserData, void *data, SInt32 size, OSType udType, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetUserDataItem(UserData theUserData, void *data, SInt32 size, OSType udType, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddUserDataText(UserData theUserData, Handle data, OSType udType, SInt32 index, SInt16 itlRegionTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetUserDataText(UserData theUserData, Handle data, OSType udType, SInt32 index, SInt16 itlRegionTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveUserDataText(UserData theUserData, OSType udType, SInt32 index, SInt16 itlRegionTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewUserData(UserData *theUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeUserData(UserData theUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewUserDataFromHandle(Handle h, UserData *theUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutUserDataIntoHandle(UserData theUserData, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMediaNextInterestingTime(Media theMedia, SInt16 interestingTimeFlags, TimeValue time, Fixed rate, TimeValue *interestingTime, TimeValue *interestingDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetTrackNextInterestingTime(Track theTrack, SInt16 interestingTimeFlags, TimeValue time, Fixed rate, TimeValue *interestingTime, TimeValue *interestingDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieNextInterestingTime(Movie theMovie, SInt16 interestingTimeFlags, SInt16 numMediaTypes, const OSType *whichMediaTypes, TimeValue time, Fixed rate, TimeValue *interestingTime, TimeValue *interestingDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateMovieFile(const FSSpec *fileSpec, OSType creator, ScriptCode scriptTag, SInt32 createMovieFileFlags, SInt16 *resRefNum, Movie *newMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteMovieFile(const FSSpec *fileSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieFromHandle(Movie *theMovie, Handle h, SInt16 newMovieFlags, Boolean *dataRefWasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieFromDataFork(Movie *theMovie, SInt16 fRefNum, SInt32 fileOffset, SInt16 newMovieFlags, Boolean *dataRefWasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMovieResource(Movie theMovie, SInt16 resRefNum, SInt16 *resId, const StringPtr resName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateMovieResource(Movie theMovie, SInt16 resRefNum, SInt16 resId, const StringPtr resName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveMovieResource(SInt16 resRefNum, SInt16 resId) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HasMovieChanged(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClearMovieChanged(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FlattenMovie(Movie theMovie, SInt32 movieFlattenFlags, const FSSpec *theFile, OSType creator, ScriptCode scriptTag, SInt32 createMovieFileFlags, SInt16 *resId, const StringPtr resName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie FlattenMovieData(Movie theMovie, SInt32 movieFlattenFlags, const FSSpec *theFile, OSType creator, ScriptCode scriptTag, SInt32 createMovieFileFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieProgressProc(Movie theMovie, MovieProgressProcPtr p, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    txtProcDefaultDisplay = 0,
    txtProcDontDisplay = 1,
    txtProcDoDisplay = 2,
};

typedef OSErr (*TextMediaProcPtr)(Handle, Movie, SInt16*, SInt32);
typedef TextMediaProcPtr TextMediaUPP;
extern TextMediaUPP NewTextMediaUPP(TextMediaProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTextMediaUPP(TextMediaUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeTextMediaUPP(Handle, Movie, SInt16*, SInt32, TextMediaUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    findTextEdgeOK = 1,
    findTextCaseSensitive = 2,
    findTextReverseSearch = 4,
    findTextWrapAround = 8,
};

extern void GetPosterBox(Movie theMovie, Rect *boxRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPosterBox(Movie theMovie, const Rect *boxRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetMovieSegmentDisplayBoundsRgn(Movie theMovie, TimeValue time, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackSegmentDisplayBoundsRgn(Track theTrack, TimeValue time, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieCoverProcs(Movie theMovie, MovieRgnCoverProc uncoverProc, MovieRgnCoverProc coverProc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GetTrackStatus(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GetMovieStatus(Movie theMovie, Track *firstProblemTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutMovieOnScrap(Movie theMovie, SInt32 movieScrapFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie NewMovieFromScrap(SInt32 newMovieFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaDataRef(Media theMedia, SInt16 index, Handle *dataRef, OSType *dataRefType, SInt32 *dataRefAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaDataRef(Media theMedia, SInt16 index, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMediaDataRef(Media theMedia, SInt16 *index, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaDataRefCount(Media theMedia, SInt16 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMoviePlayHints(Movie theMovie, SInt32 flags, SInt32 flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMediaPlayHints(Media theMedia, SInt32 flags, SInt32 flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance MovieController;

enum {
    mcActionIdle = 1,
    mcActionDraw = 2,
    mcActionActivate = 3,
    mcActionDeactivate = 4,
    mcActionMouseDown = 5,
    mcActionKey = 6,
    mcActionPlay = 8,
    mcActionGoToTime = 12,
    mcActionSetVolume = 14,
    mcActionGetVolume = 15,
    mcActionStep = 18,
    mcActionSetLooping = 21,
    mcActionGetLooping = 22,
    mcActionSetLoopIsPalindrome = 23,
    mcActionGetLoopIsPalindrome = 24,
    mcActionSetGrowBoxBounds = 25,
    mcActionControllerSizeChanged = 26,
    mcActionSetSelectionBegin = 29,
    mcActionSetSelectionDuration = 30,
    mcActionSetKeysEnabled = 32,
    mcActionGetKeysEnabled = 33,
    mcActionSetPlaySelection = 34,
    mcActionGetPlaySelection = 35,
    mcActionSetUseBadge = 36,
    mcActionGetUseBadge = 37,
    mcActionSetFlags = 38,
    mcActionGetFlags = 39,
    mcActionSetPlayEveryFrame = 40,
    mcActionGetPlayEveryFrame = 41,
    mcActionGetPlayRate = 42,
    mcActionShowBalloon = 43,
    mcActionBadgeClick = 44,
    mcActionMovieClick = 45,
    mcActionSuspend = 46,
    mcActionResume = 47,
};

typedef SInt16 mcAction;

enum {
    mcFlagSuppressMovieFrame = 1,
    mcFlagSuppressStepButtons = 2,
    mcFlagSuppressSpeakerButton = 4,
    mcFlagsUseWindowPalette = 8,
};

enum {
    mcPositionDontInvalidate = 32,
};

typedef UInt32 mcFlags;

typedef Boolean (*MCActionFilterProcPtr)(MovieController, SInt16*, void*);
typedef MCActionFilterProcPtr MCActionFilterUPP;
extern MCActionFilterUPP NewMCActionFilterUPP(MCActionFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMCActionFilterUPP(MCActionFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeMCActionFilterUPP(MovieController, SInt16*, void*, MCActionFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MCActionFilterProcPtr MCActionFilter;

enum {
    mcInfoUndoAvailable = 1,
    mcInfoCutAvailable = 2,
    mcInfoCopyAvailable = 4,
    mcInfoPasteAvailable = 8,
    mcInfoClearAvailable = 16,
    mcInfoHasSound = 32,
    mcInfoIsPlaying = 64,
    mcInfoIsLooping = 128,
    mcInfoIsInPalindrome = 256,
    mcInfoEditingEnabled = 512,
};

enum {
    mcMenuUndo = 1,
    mcMenuCut = 3,
    mcMenuCopy = 4,
    mcMenuPaste = 5,
    mcMenuClear = 6,
};

extern ComponentResult MCSetMovie(MovieController mc, Movie theMovie, WindowPtr movieWindow, Point where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCIsPlayerEvent(MovieController mc, const EventRecord *e) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCDoAction(MovieController mc, SInt16 action, void *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetControllerAttached(MovieController mc, Boolean attach) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCIsControllerAttached(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetControllerPort(MovieController mc, CGrafPtr gp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr MCGetControllerPort(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetVisible(MovieController mc, Boolean visible) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCGetVisible(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCGetControllerBoundsRect(MovieController mc, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetControllerBoundsRect(MovieController mc, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle MCGetControllerBoundsRgn(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle MCGetWindowRgn(MovieController mc, WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCMovieChanged(MovieController mc, Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetDuration(MovieController mc, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue MCGetCurrentTime(MovieController mc, TimeScale *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCNewAttachedController(MovieController mc, Movie theMovie, WindowPtr w, Point where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCDraw(MovieController mc, WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCActivate(MovieController mc, WindowPtr w, Boolean activate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCIdle(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCKey(MovieController mc, char key, SInt32 modifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCClick(MovieController mc, WindowPtr w, Point where, SInt32 when, SInt32 modifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCEnableEditing(MovieController mc, Boolean enabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 MCIsEditingEnabled(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie MCCopy(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie MCCut(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCPaste(MovieController mc, Movie srcMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCClear(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCUndo(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCPositionController(MovieController mc, const Rect *movieRect, const Rect *controllerRect, SInt32 someFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCGetControllerInfo(MovieController mc, SInt32 *someFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetClip(MovieController mc, RgnHandle theClip, RgnHandle movieClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCGetClip(MovieController mc, RgnHandle *theClip, RgnHandle *movieClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCDrawBadge(MovieController mc, RgnHandle movieRgn, RgnHandle *badgeRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetUpEditMenu(MovieController mc, SInt32 modifiers, MenuHandle mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCGetMenuString(MovieController mc, SInt32 modifiers, SInt16 item, UInt8 *aString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*MCActionFilterWithRefConProcPtr)(MovieController, SInt16, void*, SInt32);
typedef MCActionFilterWithRefConProcPtr MCActionFilterWithRefConUPP;
extern MCActionFilterWithRefConUPP NewMCActionFilterWithRefConUPP(MCActionFilterWithRefConProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMCActionFilterWithRefConUPP(MCActionFilterWithRefConUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeMCActionFilterWithRefConUPP(MovieController, SInt16, void*, SInt32, MCActionFilterWithRefConUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MCActionFilterWithRefConProcPtr MCActionFilterWithRefCon;

extern ComponentResult MCSetActionFilterWithRefCon(MovieController mc, MCActionFilterWithRefCon filter, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kMCSetMovieSelect = 2,
    kMCRemoveMovieSelect = 6,
    kMCIsPlayerEventSelect = 7,
    kMCSetActionFilterSelect = 8,
    kMCDoActionSelect = 9,
    kMCSetControllerAttachedSelect = 10,
    kMCIsControllerAttachedSelect = 11,
    kMCSetControllerPortSelect = 12,
    kMCGetControllerPortSelect = 13,
    kMCSetVisibleSelect = 14,
    kMCGetVisibleSelect = 15,
    kMCGetControllerBoundsRectSelect = 16,
    kMCSetControllerBoundsRectSelect = 17,
    kMCGetControllerBoundsRgnSelect = 18,
    kMCGetWindowRgnSelect = 19,
    kMCMovieChangedSelect = 20,
    kMCSetDurationSelect = 21,
    kMCGetCurrentTimeSelect = 22,
    kMCNewAttachedControllerSelect = 23,
    kMCDrawSelect = 24,
    kMCActivateSelect = 25,
    kMCIdleSelect = 26,
    kMCKeySelect = 27,
    kMCClickSelect = 28,
    kMCEnableEditingSelect = 29,
    kMCIsEditingEnabledSelect = 30,
    kMCCopySelect = 31,
    kMCCutSelect = 32,
    kMCPasteSelect = 33,
    kMCClearSelect = 34,
    kMCUndoSelect = 35,
    kMCPositionControllerSelect = 36,
    kMCGetControllerInfoSelect = 37,
    kMCSetClipSelect = 40,
    kMCGetClipSelect = 41,
    kMCDrawBadgeSelect = 42,
    kMCSetUpEditMenuSelect = 43,
    kMCGetMenuStringSelect = 44,
    kMCSetActionFilterWithRefConSelect = 45,
};

extern TimeBase NewTimeBase(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeTimeBase(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetTimeBaseTime(TimeBase tb, TimeScale s, TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseTime(TimeBase tb, const TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseValue(TimeBase tb, TimeValue t, TimeScale s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetTimeBaseRate(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseRate(TimeBase tb, Fixed r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetTimeBaseStartTime(TimeBase tb, TimeScale s, TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseStartTime(TimeBase tb, const TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue GetTimeBaseStopTime(TimeBase tb, TimeScale s, TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseStopTime(TimeBase tb, const TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetTimeBaseFlags(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseFlags(TimeBase tb, SInt32 timeBaseFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseMasterTimeBase(TimeBase slave, TimeBase master, const TimeRecord *slaveZero) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeBase GetTimeBaseMasterTimeBase(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseMasterClock(TimeBase slave, Component clockMeister, const TimeRecord *slaveZero) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance GetTimeBaseMasterClock(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ConvertTime(TimeRecord *inout, TimeBase newBase) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ConvertTimeScale(TimeRecord *inout, TimeScale newScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddTime(TimeRecord *dst, const TimeRecord *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SubtractTime(TimeRecord *dst, const TimeRecord *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetTimeBaseStatus(TimeBase tb, TimeRecord *unpinnedTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseZero(TimeBase tb, TimeRecord *zero) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetTimeBaseEffectiveRate(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTCallBack NewCallBack(TimeBase tb, SInt16 cbType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeCallBack(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetCallBackType(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeBase GetCallBackTimeBase(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CallMeWhen(QTCallBack cb, QTCallBackProc callBackProc, SInt32 refcon, SInt32 param1, SInt32 param2, SInt32 param3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CancelCallBack(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddCallBackToTimeBase(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveCallBackFromTimeBase(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTCallBack GetFirstCallBack(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTCallBack GetNextCallBack(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ExecuteCallBack(QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    TrackEnable = 1,
    TrackInMovie = 2,
    TrackInPreview = 4,
    TrackInPoster = 8,
};

enum {
    kClockRateIsLinear = 1,
    kClockImplementsCallBacks = 2,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MOVIES__ */
