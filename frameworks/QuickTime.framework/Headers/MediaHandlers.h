/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/MediaHandlers*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MEDIAHANDLERS__
#define __MEDIAHANDLERS__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <QuickTime/ImageCompression.h>
#include <QuickTime/Movies.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct QTCustomActionTargetRecord QTCustomActionTargetRecord;
typedef struct LevelMeterInfo LevelMeterInfo;
typedef struct MediaEQSpectrumBandsRecord MediaEQSpectrumBandsRecord;
typedef struct GetMovieCompleteParams GetMovieCompleteParams;

#if !__LP64__
struct QTCustomActionTargetRecord {
    Movie movie;
    DoMCActionUPP doMCActionCallbackProc;
    long callBackRefcon;
    Track track;
    long trackObjectRefCon;
    Track defaultTrack;
    long defaultObjectRefCon;
    long reserved1;
    long reserved2;
};
#endif

typedef QTCustomActionTargetRecord *QTCustomActionTargetPtr;

#if !__LP64__
struct LevelMeterInfo {
    short numChannels;
    UInt8 leftMeter;
    UInt8 rightMeter;
};
#endif

typedef LevelMeterInfo *LevelMeterInfoPtr;

#if !__LP64__
struct MediaEQSpectrumBandsRecord {
    short count;
    UnsignedFixedPtr frequency;
};
#endif

typedef MediaEQSpectrumBandsRecord *MediaEQSpectrumBandsRecordPtr;

typedef CodecComponent *CodecComponentPtr;

typedef CodecComponentPtr *CodecComponentHandle;

typedef void (*PrePrerollCompleteProcPtr)(MediaHandler mh, OSErr err, void *refcon);
typedef PrePrerollCompleteProcPtr PrePrerollCompleteUPP;
extern PrePrerollCompleteUPP NewPrePrerollCompleteUPP(PrePrerollCompleteProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePrePrerollCompleteUPP(PrePrerollCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePrePrerollCompleteUPP(MediaHandler mh, OSErr err, void *refcon, PrePrerollCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kEmptyPurgableChunksOverAllowance = 1,
};

extern ComponentResult CallComponentExecuteWiredAction(ComponentInstance ci, QTAtomContainer actionContainer, QTAtom actionAtom, QTCustomActionTargetPtr target, QTEventRecordPtr event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetChunkManagementFlags(MediaHandler mh, UInt32 flags, UInt32 flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaGetChunkManagementFlags(MediaHandler mh, UInt32 *flags) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaSetPurgeableChunkMemoryAllowance(MediaHandler mh, Size allowance) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaGetPurgeableChunkMemoryAllowance(MediaHandler mh, Size *allowance) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaEmptyAllPurgeableChunks(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaSetSoundBalance(MediaHandler mh, short balance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundBalance(MediaHandler mh, short *balance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetOffscreenBufferSize(MediaHandler mh, Rect *bounds, short depth, CTabHandle ctab) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetHints(MediaHandler mh, long hints) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetName(MediaHandler mh, Str255 name, long requestedLanguage, long *actualLanguage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaForceUpdate(MediaHandler mh, long forceUpdateFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetDrawingRgn(MediaHandler mh, RgnHandle *partialRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGSetActiveSegment(MediaHandler mh, TimeValue activeStart, TimeValue activeDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaInvalidateRegion(MediaHandler mh, RgnHandle invalRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetNextStepTime(MediaHandler mh, short flags, TimeValue mediaTimeIn, TimeValue *mediaTimeOut, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetNonPrimarySourceData(MediaHandler mh, long inputIndex, long dataDescriptionSeed, Handle dataDescription, void *data, long dataSize, ICMCompletionProcRecordPtr asyncCompletionProc, ICMConvertDataFormatUPP transferProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaChangedNonPrimarySource(MediaHandler mh, long inputIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTrackReferencesChanged(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSampleDataPointer(MediaHandler mh, long sampleNum, Ptr *dataPtr, long *dataSize, long *sampleDescIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaReleaseSampleDataPointer(MediaHandler mh, long sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTrackPropertyAtomChanged(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetTrackInputMapReference(MediaHandler mh, QTAtomContainer inputMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetVideoParam(MediaHandler mh, long whichParam, unsigned short *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetVideoParam(MediaHandler mh, long whichParam, unsigned short *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaCompare(MediaHandler mh, Boolean *isOK, Media srcMedia, ComponentInstance srcMediaComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetClock(MediaHandler mh, ComponentInstance *clock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetSoundOutputComponent(MediaHandler mh, Component outputComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundOutputComponent(MediaHandler mh, Component *outputComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetSoundLocalizationData(MediaHandler mh, Handle data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetInvalidRegion(MediaHandler mh, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSampleDescriptionB2N(MediaHandler mh, SampleDescriptionHandle sampleDescriptionH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSampleDescriptionN2B(MediaHandler mh, SampleDescriptionHandle sampleDescriptionH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaQueueNonPrimarySourceData(MediaHandler mh, long inputIndex, long dataDescriptionSeed, Handle dataDescription, void *data, long dataSize, ICMCompletionProcRecordPtr asyncCompletionProc, const ICMFrameTimeRecord *frameTime, ICMConvertDataFormatUPP transferProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaFlushNonPrimarySourceData(MediaHandler mh, long inputIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetURLLink(MediaHandler mh, Point displayWhere, Handle *urlLink) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaMakeMediaTimeTable(MediaHandler mh, long **offsets, TimeValue startTime, TimeValue endTime, TimeValue timeIncrement, short firstDataRefIndex, short lastDataRefIndex, long *retDataRefSkew) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaHitTestForTargetRefCon(MediaHandler mh, long flags, Point loc, long *targetRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaHitTestTargetRefCon(MediaHandler mh, long targetRefCon, long flags, Point loc, Boolean *wasHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetActionsForQTEvent(MediaHandler mh, QTEventRecordPtr event, long targetRefCon, QTAtomContainer *container, QTAtom *atom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaDisposeTargetRefCon(MediaHandler mh, long targetRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTargetRefConsEqual(MediaHandler mh, long firstRefCon, long secondRefCon, Boolean *equal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetActionsCallback(MediaHandler mh, ActionsUPP actionsCallbackProc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPrePrerollBegin(MediaHandler mh, TimeValue time, Fixed rate, PrePrerollCompleteUPP completeProc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPrePrerollCancel(MediaHandler mh, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaEnterEmptyEdit(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaCurrentMediaQueuedData(MediaHandler mh, long *milliSecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetEffectiveVolume(MediaHandler mh, short *volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaResolveTargetRefCon(MediaHandler mh, QTAtomContainer container, QTAtom atom, long *targetRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundLevelMeteringEnabled(MediaHandler mh, Boolean *enabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetSoundLevelMeteringEnabled(MediaHandler mh, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundLevelMeterInfo(MediaHandler mh, LevelMeterInfoPtr levelInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetEffectiveSoundBalance(MediaHandler mh, short *balance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetScreenLock(MediaHandler mh, Boolean lockIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetDoMCActionCallback(MediaHandler mh, DoMCActionUPP doMCActionCallbackProc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetErrorString(MediaHandler mh, ComponentResult theError, Str255 errorString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundEqualizerBands(MediaHandler mh, MediaEQSpectrumBandsRecordPtr spectrumInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetSoundEqualizerBands(MediaHandler mh, MediaEQSpectrumBandsRecordPtr spectrumInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundEqualizerBandLevels(MediaHandler mh, UInt8 *bandLevels) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaDoIdleActions(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetSoundBassAndTreble(MediaHandler mh, short bass, short treble) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSoundBassAndTreble(MediaHandler mh, short *bass, short *treble) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTimeBaseChanged(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaMCIsPlayerEvent(MediaHandler mh, const EventRecord *e, Boolean *handledIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetMediaLoadState(MediaHandler mh, long *mediaLoadState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaVideoOutputChanged(MediaHandler mh, ComponentInstance vout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaEmptySampleCache(MediaHandler mh, long sampleNum, long sampleCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetPublicInfo(MediaHandler mh, OSType infoSelector, void *infoDataPtr, Size *ioDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetPublicInfo(MediaHandler mh, OSType infoSelector, void *infoDataPtr, Size dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetUserPreferredCodecs(MediaHandler mh, CodecComponentHandle *userPreferredCodecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetUserPreferredCodecs(MediaHandler mh, CodecComponentHandle userPreferredCodecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaRefConSetProperty(MediaHandler mh, long refCon, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaRefConGetProperty(MediaHandler mh, long refCon, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaNavigateTargetRefCon(MediaHandler mh, long navigation, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult MediaGGetIdleManager(MediaHandler mh, IdleManager *pim) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MediaGSetIdleManager(MediaHandler mh, IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MediaGGetLatency(MediaHandler mh, TimeRecord *latency) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult MediaSetGraphicsMode(MediaHandler mh, long mode, const RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetGraphicsMode(MediaHandler mh, long *mode, RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetTrackApertureModeDimensionsUsingSampleDescription(MediaHandler mh, SampleDescriptionHandle sampleDesc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern ComponentResult MediaGetApertureModeClipRectForSampleDescriptionIndex(MediaHandler mh, long sampleDescIndex, FixedRect *clipFixedRectOut, OSType apertureMode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern ComponentResult MediaGetApertureModeMatrixForSampleDescriptionIndex(MediaHandler mh, long sampleDescIndex, MatrixRecord *matrixOut, OSType apertureMode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern ComponentResult MediaGenerateApertureModeDimensions(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    handlerHasSpatial = 1,
    handlerCanClip = 2,
    handlerCanMatte = 4,
    handlerCanTransferMode = 8,
    handlerNeedsBuffer = 16,
    handlerNoIdle = 32,
    handlerNoScheduler = 64,
    handlerWantsTime = 128,
    handlerCGrafPortOnly = 256,
};

enum {
    mMustDraw = 8,
    mAtEnd = 16,
    mPreflightDraw = 32,
};

enum {
    mDidDraw = 1,
    mNeedsToDraw = 4,
};

struct GetMovieCompleteParams {
    SInt16 version;
    Movie theMovie;
    Track theTrack;
    Media theMedia;
    TimeScale movieScale;
    TimeScale mediaScale;
    TimeValue movieDuration;
    TimeValue trackDuration;
    TimeValue mediaDuration;
    Fixed effectiveRate;
    TimeBase timeBase;
    SInt16 volume;
    Fixed width;
    Fixed height;
    MatrixRecord trackMovieMatrix;
    CGrafPtr moviePort;
    GDHandle movieGD;
    PixMapHandle trackMatte;
};

enum {
    kMediaInitializeSelect = 1281,
    kMediaSetHandlerCapabilitiesSelect = 1282,
    kMediaIdleSelect = 1283,
    kMediaGetMediaInfoSelect = 1284,
    kMediaPutMediaInfoSelect = 1285,
    kMediaSetActiveSelect = 1286,
    kMediaSetRateSelect = 1287,
    kMediaGGetStatusSelect = 1288,
    kMediaTrackEditedSelect = 1289,
    kMediaSetMediaTimeScaleSelect = 1290,
    kMediaSetMovieTimeScaleSelect = 1291,
    kMediaSetGWorldSelect = 1292,
    kMediaSetDimensionsSelect = 1293,
    kMediaSetClipSelect = 1294,
    kMediaSetMatrixSelect = 1295,
    kMediaGetTrackOpaqueSelect = 1296,
    kMediaSetGraphicsModeSelect = 1297,
    kMediaGetGraphicsModeSelect = 1298,
    kMediaGSetVolumeSelect = 1299,
    kMediaSetSoundBalanceSelect = 1300,
    kMediaGetSoundBalanceSelect = 1301,
    kMediaGetNextBoundsChangeSelect = 1302,
    kMediaGetSrcRgnSelect = 1303,
    kMediaPrerollSelect = 1304,
};

extern ComponentResult MediaInitialize(ComponentInstance ci, GetMovieCompleteParams *gmc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetHandlerCapabilities(ComponentInstance ci, SInt32 flags, SInt32 flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaIdle(ComponentInstance ci, TimeValue atMediaTime, SInt32 flagsIn, SInt32 *flagsOut, const TimeRecord *movieTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetMediaInfo(ComponentInstance ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPutMediaInfo(ComponentInstance ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetActive(ComponentInstance ci, Boolean enableMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetRate(ComponentInstance ci, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGGetStatus(ComponentInstance ci, ComponentResult *statusErr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTrackEdited(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMediaTimeScale(ComponentInstance ci, TimeScale newTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMovieTimeScale(ComponentInstance ci, TimeScale newTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetGWorld(ComponentInstance ci, CGrafPtr aPort, GDHandle aGD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetDimensions(ComponentInstance ci, Fixed width, Fixed height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetClip(ComponentInstance ci, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMatrix(ComponentInstance ci, MatrixRecord *trackMovieMatrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetTrackOpaque(ComponentInstance ci, Boolean *trackIsOpaque) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGSetVolume(ComponentInstance ci, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetNextBoundsChange(ComponentInstance ci, TimeValue *when) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSrcRgn(ComponentInstance ci, RgnHandle rgn, TimeValue atMediaTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPreroll(ComponentInstance ci, TimeValue time, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSampleDescriptionChanged(ComponentInstance ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaHasCharacteristic(ComponentInstance ci, OSType characteristic, Boolean *hasIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MEDIAHANDLERS__ */
