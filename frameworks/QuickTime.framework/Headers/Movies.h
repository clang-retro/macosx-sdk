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
#include <CoreAudio/CoreAudioTypes.h>
#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct QTUUID QTUUID;
typedef struct QTNewMoviePropertyElement QTNewMoviePropertyElement;
typedef struct SampleReferenceRecord SampleReferenceRecord;
typedef struct SampleReference64Record SampleReference64Record;
typedef struct QTEventRecord QTEventRecord;
typedef struct ModifierTrackGraphicsModeRecord ModifierTrackGraphicsModeRecord;
typedef struct QTAtomSpec QTAtomSpec;
typedef struct QTErrorReplacementRecord QTErrorReplacementRecord;
typedef struct QTBandwidthUsageRecord QTBandwidthUsageRecord;
typedef struct QTScheduledBandwidthUsageRecord QTScheduledBandwidthUsageRecord;
typedef struct QTScheduledBandwidthRecord QTScheduledBandwidthRecord;
typedef struct QTRuntimeSpriteDescStruct QTRuntimeSpriteDescStruct;
typedef struct QTAudioContextInsertRegistryInfo QTAudioContextInsertRegistryInfo;
typedef struct TrackRecord TrackRecord;
typedef struct MediaRecord MediaRecord;
typedef struct UserDataRecord UserDataRecord;
typedef struct TrackEditStateRecord TrackEditStateRecord;
typedef struct MovieEditStateRecord MovieEditStateRecord;
typedef struct SampleDescription SampleDescription;
typedef struct SoundDescription SoundDescription;
typedef struct TextDescription TextDescription;
typedef struct CallBackRecord CallBackRecord;
typedef struct QTCallBackHeader QTCallBackHeader;

typedef OSType QTPropertyClass;

typedef OSType QTPropertyID;

typedef OSType QTPropertyValueType;

typedef void *QTPropertyValuePtr;

typedef const void *ConstQTPropertyValuePtr;

typedef struct OpaqueQTAudioContext *QTAudioContextRef;

typedef struct MovieAudioExtractionRefRecord *MovieAudioExtractionRef;

typedef struct QTRestrictionSetRecord *QTRestrictionSet;

typedef struct IdleManagerRecord *IdleManager;

typedef struct SpriteWorldRecord *SpriteWorld;

typedef struct SpriteRecord *Sprite;

typedef struct QTTweenerRecord *QTTweener;

typedef struct OpaqueQTMetaDataRef *QTMetaDataRef;

typedef UInt64 QTMetaDataItem;

typedef OSType QTMetaDataStorageFormat;

typedef OSType QTMetaDataKeyFormat;

typedef OSType QTMetaDataPropertyClass;

typedef struct QTBandwidthUsageRecord *QTBandwidthReference;

typedef struct QTScheduledBandwidthUsageRecord *QTScheduledBandwidthReference;

typedef SInt32 QTParameterDialog;

typedef UInt32 QTSampleDescriptionID;

typedef struct OpaqueQTSampleTable *QTMutableSampleTableRef;

typedef const struct OpaqueQTSampleTable *QTSampleTableRef;

typedef UInt32 SpriteWorldFlags;

typedef UInt32 SpriteHitTestFlags;

typedef SInt16 SpriteImageIndex;

typedef UInt32 SpritePropertyID;

typedef Float32 QTFloatSingle;

typedef Float64 QTFloatDouble;

#if !__LP64__
struct QTUUID {
    UInt32 data1;
    UInt16 data2;
    UInt16 data3;
    UInt8 data4[8];
};
#endif

typedef QTUUID QTMediaContextID;

#if !__LP64__
struct QTNewMoviePropertyElement {
    QTPropertyClass propClass;
    QTPropertyID propID;
    ByteCount propValueSize;
    QTPropertyValuePtr propValueAddress;
    OSStatus propStatus;
};
#endif

#if !__LP64__
struct SampleReferenceRecord {
    long dataOffset;
    long dataSize;
    TimeValue durationPerSample;
    long numberOfSamples;
    short sampleFlags;
};
#endif

typedef SampleReferenceRecord *SampleReferencePtr;

#if !__LP64__
struct SampleReference64Record {
    wide dataOffset;
    unsigned long dataSize;
    TimeValue durationPerSample;
    unsigned long numberOfSamples;
    short sampleFlags;
};
#endif

typedef SampleReference64Record *SampleReference64Ptr;

#if !__LP64__
struct QTEventRecord {
    long version;
    OSType eventType;
    Point where;
    long flags;
    long payloadRefcon;
    long param1;
    long param2;
    long param3;
};
#endif

typedef QTEventRecord *QTEventRecordPtr;

#if !__LP64__
struct ModifierTrackGraphicsModeRecord {
    long graphicsMode;
    RGBColor opColor;
};
#endif

#if !__LP64__
struct QTAtomSpec {
    QTAtomContainer container;
    QTAtom atom;
};
#endif

typedef QTAtomSpec *QTAtomSpecPtr;

#if !__LP64__
struct QTErrorReplacementRecord {
    long numEntries;
    StringPtr replacementString[1];
};
#endif

typedef QTErrorReplacementRecord *QTErrorReplacementPtr;

struct QTBandwidthUsageRecord {
    long reserved;
};

struct QTScheduledBandwidthUsageRecord {
    long reserved;
};

typedef void (*MoviesErrorProcPtr)(OSErr theErr, long refcon);
typedef MoviesErrorProcPtr MoviesErrorUPP;
extern MoviesErrorUPP NewMoviesErrorUPP(MoviesErrorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMoviesErrorUPP(MoviesErrorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeMoviesErrorUPP(OSErr theErr, long refcon, MoviesErrorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*MovieDrawingCompleteProcPtr)(Movie theMovie, long refCon);
typedef MovieDrawingCompleteProcPtr MovieDrawingCompleteUPP;
extern MovieDrawingCompleteUPP NewMovieDrawingCompleteUPP(MovieDrawingCompleteProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieDrawingCompleteUPP(MovieDrawingCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieDrawingCompleteUPP(Movie theMovie, long refCon, MovieDrawingCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef TrackRecord *Track;

typedef OSErr (*TrackTransferProcPtr)(Track t, long refCon);
typedef TrackTransferProcPtr TrackTransferUPP;
extern TrackTransferUPP NewTrackTransferUPP(TrackTransferProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTrackTransferUPP(TrackTransferUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeTrackTransferUPP(Track t, long refCon, TrackTransferUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*GetMovieProcPtr)(long offset, long size, void *dataPtr, void *refCon);
typedef GetMovieProcPtr GetMovieUPP;
extern GetMovieUPP NewGetMovieUPP(GetMovieProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeGetMovieUPP(GetMovieUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeGetMovieUPP(long offset, long size, void *dataPtr, void *refCon, GetMovieUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*MoviePrePrerollCompleteProcPtr)(Movie theMovie, OSErr prerollErr, void *refcon);
typedef MoviePrePrerollCompleteProcPtr MoviePrePrerollCompleteUPP;
extern MoviePrePrerollCompleteUPP NewMoviePrePrerollCompleteUPP(MoviePrePrerollCompleteProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMoviePrePrerollCompleteUPP(MoviePrePrerollCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeMoviePrePrerollCompleteUPP(Movie theMovie, OSErr prerollErr, void *refcon, MoviePrePrerollCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*MovieExecuteWiredActionsProcPtr)(Movie theMovie, void *refcon, long flags, QTAtomContainer wiredActions);
typedef MovieExecuteWiredActionsProcPtr MovieExecuteWiredActionsUPP;
extern MovieExecuteWiredActionsUPP NewMovieExecuteWiredActionsUPP(MovieExecuteWiredActionsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieExecuteWiredActionsUPP(MovieExecuteWiredActionsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieExecuteWiredActionsUPP(Movie theMovie, void *refcon, long flags, QTAtomContainer wiredActions, MovieExecuteWiredActionsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*ActionsProcPtr)(void *refcon, Track targetTrack, long targetRefCon, QTEventRecordPtr theEvent);
typedef ActionsProcPtr ActionsUPP;
extern ActionsUPP NewActionsUPP(ActionsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeActionsUPP(ActionsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeActionsUPP(void *refcon, Track targetTrack, long targetRefCon, QTEventRecordPtr theEvent, ActionsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DoMCActionProcPtr)(void *refcon, short action, void *params, Boolean *handled);
typedef DoMCActionProcPtr DoMCActionUPP;
extern DoMCActionUPP NewDoMCActionUPP(DoMCActionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDoMCActionUPP(DoMCActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDoMCActionUPP(void *refcon, short action, void *params, Boolean *handled, DoMCActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance MovieController;

typedef Boolean (*MCActionNotificationProcPtr)(MovieController mc, short action, void *params, UInt32 inFlags, UInt32 *outFlags, void *refCon);
typedef MCActionNotificationProcPtr MCActionNotificationUPP;
extern MCActionNotificationUPP NewMCActionNotificationUPP(MCActionNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeMCActionNotificationUPP(MCActionNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern Boolean InvokeMCActionNotificationUPP(MovieController mc, short action, void *params, UInt32 inFlags, UInt32 *outFlags, void *refCon, MCActionNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*QTSyncTaskProcPtr)(void *task);
typedef QTSyncTaskProcPtr QTSyncTaskUPP;
extern QTSyncTaskUPP NewQTSyncTaskUPP(QTSyncTaskProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTSyncTaskUPP(QTSyncTaskUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQTSyncTaskUPP(void *task, QTSyncTaskUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTBandwidthNotificationProcPtr)(long flags, void *reserved, void *refcon);
typedef QTBandwidthNotificationProcPtr QTBandwidthNotificationUPP;
extern QTBandwidthNotificationUPP NewQTBandwidthNotificationUPP(QTBandwidthNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTBandwidthNotificationUPP(QTBandwidthNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTBandwidthNotificationUPP(long flags, void *reserved, void *refcon, QTBandwidthNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*QTEffectListFilterProcPtr)(Component effect, long effectMinSource, long effectMaxSource, OSType majorClass, OSType minorClass, void *refcon);
typedef QTEffectListFilterProcPtr QTEffectListFilterUPP;
extern QTEffectListFilterUPP NewQTEffectListFilterUPP(QTEffectListFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTEffectListFilterUPP(QTEffectListFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean InvokeQTEffectListFilterUPP(Component effect, long effectMinSource, long effectMaxSource, OSType majorClass, OSType minorClass, void *refcon, QTEffectListFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef void (*QTNextTaskNeededSoonerCallbackProcPtr)(TimeValue duration, unsigned long flags, void *refcon);
typedef QTNextTaskNeededSoonerCallbackProcPtr QTNextTaskNeededSoonerCallbackUPP;
extern QTNextTaskNeededSoonerCallbackUPP NewQTNextTaskNeededSoonerCallbackUPP(QTNextTaskNeededSoonerCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeQTNextTaskNeededSoonerCallbackUPP(QTNextTaskNeededSoonerCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeQTNextTaskNeededSoonerCallbackUPP(TimeValue duration, unsigned long flags, void *refcon, QTNextTaskNeededSoonerCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*QTMoviePropertyListenerProcPtr)(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData);
typedef QTMoviePropertyListenerProcPtr QTMoviePropertyListenerUPP;
extern QTMoviePropertyListenerUPP NewQTMoviePropertyListenerUPP(QTMoviePropertyListenerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTMoviePropertyListenerUPP(QTMoviePropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void InvokeQTMoviePropertyListenerUPP(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData, QTMoviePropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef void (*QTTrackPropertyListenerProcPtr)(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData);
typedef QTTrackPropertyListenerProcPtr QTTrackPropertyListenerUPP;
extern QTTrackPropertyListenerUPP NewQTTrackPropertyListenerUPP(QTTrackPropertyListenerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void DisposeQTTrackPropertyListenerUPP(QTTrackPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void InvokeQTTrackPropertyListenerUPP(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData, QTTrackPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef void (*QTProcessPropertyListenerProcPtr)(QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData);
typedef QTProcessPropertyListenerProcPtr QTProcessPropertyListenerUPP;
extern QTProcessPropertyListenerUPP NewQTProcessPropertyListenerUPP(QTProcessPropertyListenerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTProcessPropertyListenerUPP(QTProcessPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void InvokeQTProcessPropertyListenerUPP(QTPropertyClass inPropClass, QTPropertyID inPropID, void *inUserData, QTProcessPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef OSErr (*QTMissingSoftwareCallbackProcPtr)(OSErr err, long flags, void *refCon);
typedef QTMissingSoftwareCallbackProcPtr QTMissingSoftwareCallbackUPP;
extern QTMissingSoftwareCallbackUPP NewQTMissingSoftwareCallbackUPP(QTMissingSoftwareCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void DisposeQTMissingSoftwareCallbackUPP(QTMissingSoftwareCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSErr InvokeQTMissingSoftwareCallbackUPP(OSErr err, long flags, void *refCon, QTMissingSoftwareCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef void (*QTMessageDispatchProcPtr)(QTAtomContainer message, void *refcon);
typedef QTMessageDispatchProcPtr QTMessageDispatchUPP;
extern QTMessageDispatchUPP NewQTMessageDispatchUPP(QTMessageDispatchProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTMessageDispatchUPP(QTMessageDispatchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void InvokeQTMessageDispatchUPP(QTAtomContainer message, void *refcon, QTMessageDispatchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef OSErr (*UseThisTrackForTimeTableProcPtr)(Movie theMovie, Track candidateTrack, OSType *mediaType, void *refcon, Boolean *useThisTrack);
typedef UseThisTrackForTimeTableProcPtr UseThisTrackForTimeTableUPP;
extern UseThisTrackForTimeTableUPP NewUseThisTrackForTimeTableUPP(UseThisTrackForTimeTableProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeUseThisTrackForTimeTableUPP(UseThisTrackForTimeTableUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeUseThisTrackForTimeTableUPP(Movie theMovie, Track candidateTrack, OSType *mediaType, void *refcon, Boolean *useThisTrack, UseThisTrackForTimeTableUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTFlattenCallBackProcPtr)(long flags, void *refcon);
typedef QTFlattenCallBackProcPtr QTFlattenCallBackUPP;
extern QTFlattenCallBackUPP NewQTFlattenCallBackUPP(QTFlattenCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void DisposeQTFlattenCallBackUPP(QTFlattenCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr InvokeQTFlattenCallBackUPP(long flags, void *refcon, QTFlattenCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr EnterMoviesOnThread(UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr ExitMoviesOnThread(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr AttachMovieToCurrentThread(Movie m) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr DetachMovieFromCurrentThread(Movie m) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr GetMovieThreadAttachState(Movie m, Boolean *outAttachedToCurrentThread, Boolean *outAttachedToAnyThread) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr AttachTimeBaseToCurrentThread(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr DetachTimeBaseFromCurrentThread(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr GetTimeBaseThreadAttachState(TimeBase inTimeBase, Boolean *outAttachedToCurrentThread, Boolean *outAttachedToAnyThread) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr PrePrerollMovie(Movie m, TimeValue time, Fixed Rate, MoviePrePrerollCompleteUPP proc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AbortPrePrerollMovie(Movie m, OSErr err) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PreflightMovie(Movie m, long flags, MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetMovieLoadState(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMaxLoadedTimeInMovie(Movie theMovie, TimeValue *time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTMovieNeedsTimeTable(Movie theMovie, Boolean *needsTimeTable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetDataRefMaxFileOffset(Movie movieH, OSType dataRefType, Handle dataRef, long *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TaskMovie(Movie theMovie, long maxMilliSecToUse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InvalidateMovieRegion(Movie theMovie, RgnHandle invalidRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieDrawingCompleteProc(Movie theMovie, long flags, MovieDrawingCompleteUPP proc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*MovieRgnCoverProcPtr)(Movie, RgnHandle, SInt32);
typedef MovieRgnCoverProcPtr MovieRgnCoverUPP;
extern MovieRgnCoverUPP NewMovieRgnCoverUPP(MovieRgnCoverProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieRgnCoverUPP(MovieRgnCoverUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieRgnCoverUPP(Movie, RgnHandle, SInt32, MovieRgnCoverUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieCoverProcs(Movie theMovie, MovieRgnCoverUPP *uncoverProc, MovieRgnCoverUPP *coverProc, long *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*MovieProgressProcPtr)(Movie, SInt16, SInt16, Fixed, SInt32);
typedef MovieProgressProcPtr MovieProgressUPP;
extern MovieProgressUPP NewMovieProgressUPP(MovieProgressProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieProgressUPP(MovieProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieProgressUPP(Movie, SInt16, SInt16, Fixed, SInt32, MovieProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieProgressProc(Movie theMovie, MovieProgressUPP *p, long *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CTabHandle GetMovieColorTable(Movie theMovie, CTabHandle *ctab) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieColorTable(Movie theMovie, CTabHandle ctab) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMovieCompositeBufferFlags(Movie theMovie, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMovieCompositeBufferFlags(Movie theMovie, long *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieVideoOutput(Movie theMovie, ComponentInstance vout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieNaturalBoundsRect(Movie theMovie, Rect *naturalBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetMovieEffectiveRate(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetMovieMaxBitDepth(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetMovieSeed(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetMovieIndTrackType(Movie theMovie, long index, OSType trackType, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieDefaultDataRef(Movie theMovie, Handle *dataRef, OSType *dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieDefaultDataRef(Movie theMovie, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieAnchorDataRef(Movie theMovie, Handle *dataRef, OSType *dataRefType, long *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieAnchorDataRef(Movie theMovie, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieParentTrack(Movie theMovie, Track parentTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieParentTrack(Movie theMovie, Track *parentTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieRateChangeConstraints(Movie theMovie, TimeRecord *minimumDelay, TimeRecord *maximumDelay) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern QTAtomContainer GetMovieQTList(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMoviePropertyAtom(Movie theMovie, QTAtomContainer *propertyAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMoviePropertyAtom(Movie theMovie, QTAtomContainer propertyAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieIdleManager(Movie theMovie, IdleManager *idleMgr) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr SetMovieUseTrackForTimeTableCallBack(Movie theMovie, UseThisTrackForTimeTableUPP proc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMovieExecuteWiredActionsProc(Movie theMovie, MovieExecuteWiredActionsUPP proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveMovieExecuteWiredActionsProc(Movie theMovie, MovieExecuteWiredActionsUPP proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MovieExecuteWiredActions(Movie theMovie, long flags, QTAtomContainer actions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieMovieControllerAssociationForIdleManager(Movie theMovie, MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr ChooseMovieClock(Movie m, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMovieBufferGWorld(Movie m, GWorldPtr gw) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieDataSize64(Movie theMovie, TimeValue startTime, TimeValue duration, wide *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackDataSize64(Track theTrack, TimeValue startTime, TimeValue duration, wide *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MediaRecord *Media;

extern OSErr GetMediaDataSize64(Media theMedia, TimeValue startTime, TimeValue duration, wide *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaDataSizeTime64(Media theMedia, TimeValue64 startDisplayTime, TimeValue64 displayDuration, SInt64 *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr NewMovieFromDataFork64(Movie *theMovie, long fRefNum, const wide *fileOffset, short newMovieFlags, Boolean *dataRefWasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieFromUserProc(Movie *m, short flags, Boolean *dataRefWasChanged, GetMovieUPP getProc, void *refCon, Handle defaultDataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieFromDataRef(Movie *m, short flags, short *id, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewMovieForDataRefFromHandle(Movie *theMovie, Handle h, short newMovieFlags, Boolean *dataRefWasChanged, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef ComponentInstance DataHandler;

extern OSErr NewMovieFromStorageOffset(DataHandler dh, Movie *theMovie, const wide *fileOffset, short newMovieFlags, Boolean *dataRefWasChanged) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr NewMovieFromStorage(DataHandler dh, Movie *theMovie, short *resId, StringPtr resName, short newMovieFlags, Boolean *dataRefWasChanged) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus NewMovieFromProperties(ItemCount inputPropertyCount, QTNewMoviePropertyElement *inputProperties, ItemCount outputPropertyCount, QTNewMoviePropertyElement *outputProperties, Movie *theMovie) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr PutMovieIntoDataFork64(Movie theMovie, long fRefNum, const wide *offset, unsigned long maxSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutMovieForDataRefIntoHandle(Movie theMovie, Handle dataRef, OSType dataRefType, Handle publicMovie) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr CreateMovieStorage(Handle dataRef, OSType dataRefType, OSType creator, ScriptCode scriptTag, long createMovieFileFlags, DataHandler *outDataHandler, Movie *newmovie) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr OpenMovieStorage(Handle dataRef, OSType dataRefType, long flags, DataHandler *outDataHandler) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr CloseMovieStorage(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr DeleteMovieStorage(Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr AddMovieToStorage(Movie theMovie, DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr UpdateMovieInStorage(Movie theMovie, DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr PutMovieIntoStorage(Movie theMovie, DataHandler dh, const wide *offset, unsigned long maxSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr RemoveMovieFromStorage(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr CreateShortcutMovieFile(const FSSpec *fileSpec, OSType creator, ScriptCode scriptTag, long createMovieFileFlags, Handle targetDataRef, OSType targetDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateMovieFileUnicode(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, OSType creator, ScriptCode scriptTag, long createMovieFileFlags, short *resRefNum, Movie *newmovie) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr OpenMovieFileUnicode(const FSRef *fileRef, short *resRefNum, SInt8 permission) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr DeleteMovieFileUnicode(const FSRef *fileRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr CanQuickTimeOpenFile(FSSpecPtr fileSpec, OSType fileType, OSType fileNameExtension, Boolean *outCanOpenWithGraphicsImporter, Boolean *outCanOpenAsMovie, Boolean *outPreferGraphicsImporter, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CanQuickTimeOpenDataRef(Handle dataRef, OSType dataRefType, Boolean *outCanOpenWithGraphicsImporter, Boolean *outCanOpenAsMovie, Boolean *outPreferGraphicsImporter, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMovieImporterForDataRef(OSType dataRefType, Handle dataRef, long flags, Component *importer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ConvertMovieToDataRef(Movie theMovie, Track onlyTrack, Handle dataRef, OSType dataRefType, OSType fileType, OSType creator, long flags, ComponentInstance userComp) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr ConvertDataRefToMovieDataRef(Handle inputDataRef, OSType inputDataRefType, Handle movieDataRef, OSType movieDataRefType, OSType creator, long flags, ComponentInstance userComp, MovieProgressUPP proc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Movie FlattenMovieDataToDataRef(Movie theMovie, long movieFlattenFlags, Handle dataRef, OSType dataRefType, OSType creator, ScriptCode scriptTag, long createMovieFileFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FlattenMovieDataWithProc(Movie theMovie, long movieFlattenFlags, const FSSpec *theFile, OSType creator, ScriptCode scriptTag, long createMovieFileFlags, QTFlattenCallBackUPP proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr ShowMovieInformation(Movie theMovie, ModalFilterUPP filterProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetMovieRestrictions(Movie theMovie, QTRestrictionSet *outRestrictionSet, UInt32 *outSeed) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTRestrictionsGetInfo(QTRestrictionSet inRestrictionSet, long *outRestrictionClassCount, long *outSeed) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTRestrictionsGetIndClass(QTRestrictionSet inRestrictionSet, long inIndex, OSType *outClass) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTRestrictionsGetItem(QTRestrictionSet inRestrictionSet, OSType inRestrictionClass, UInt32 *outRestrictions) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTGetSupportedRestrictions(OSType inRestrictionClass, UInt32 *outRestrictionIDs) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTCreateUUID(QTUUID *outUUID, long creationFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean QTEqualUUIDs(const QTUUID *uuid1, const QTUUID *uuid2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTGetMoviePropertyInfo(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetMovieProperty(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTSetMovieProperty(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTAddMoviePropertyListener(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, QTMoviePropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTRemoveMoviePropertyListener(Movie inMovie, QTPropertyClass inPropClass, QTPropertyID inPropID, QTMoviePropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetTrackPropertyInfo(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTGetTrackProperty(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTSetTrackProperty(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTAddTrackPropertyListener(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, QTTrackPropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTRemoveTrackPropertyListener(Track inTrack, QTPropertyClass inPropClass, QTPropertyID inPropID, QTTrackPropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTGetProcessPropertyInfo(QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetProcessProperty(QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTSetProcessProperty(QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTAddProcessPropertyListener(QTPropertyClass inPropClass, QTPropertyID inPropID, QTProcessPropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTRemoveProcessPropertyListener(QTPropertyClass inPropClass, QTPropertyID inPropID, QTProcessPropertyListenerUPP inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus SetMovieVisualContext(Movie movie, QTVisualContextRef visualContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieVisualContext(Movie movie, QTVisualContextRef *visualContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioContext(Movie movie, QTAudioContextRef audioContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioContext(Movie movie, QTAudioContextRef *audioContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioGain(Movie m, Float32 gain, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioGain(Movie m, Float32 *gain, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetTrackAudioGain(Track t, Float32 gain, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetTrackAudioGain(Track t, Float32 *gain, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioBalance(Movie m, Float32 leftRight, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioBalance(Movie m, Float32 *leftRight, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioFade(Movie m, Float32 frontBack, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioFade(Movie m, Float32 *frontBack, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioMute(Movie m, Boolean muted, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioMute(Movie m, Boolean *muted, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetTrackAudioMute(Track t, Boolean muted, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetTrackAudioMute(Track t, Boolean *muted, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioVolumeMeteringEnabled(Movie m, FourCharCode whatMixToMeter, Boolean enabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioVolumeMeteringEnabled(Movie m, FourCharCode whatMixToMeter, Boolean *enabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioVolumeLevels(Movie m, FourCharCode whatMixToMeter, void *pAveragePowerLevels, void *pPeakHoldLevels) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetTrackAudioVolumeMeteringEnabled(Track t, Boolean enabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetTrackAudioVolumeMeteringEnabled(Track t, Boolean *enabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetTrackAudioVolumeLevels(Track t, void *pAveragePowerLevels, void *pPeakHoldLevels) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieAudioFrequencyMeteringNumBands(Movie m, FourCharCode whatMixToMeter, UInt32 *ioNumBands) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioFrequencyMeteringNumBands(Movie m, FourCharCode whatMixToMeter, UInt32 *outNumBands) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioFrequencyMeteringBandFrequencies(Movie m, FourCharCode whatMixToMeter, UInt32 numBands, Float32 *outBandFrequencies) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieAudioFrequencyLevels(Movie m, FourCharCode whatMixToMeter, void *pAveragePowerLevels) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionBegin(Movie m, UInt32 flags, MovieAudioExtractionRef *outSession) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionEnd(MovieAudioExtractionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionGetPropertyInfo(MovieAudioExtractionRef session, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionGetProperty(MovieAudioExtractionRef session, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionSetProperty(MovieAudioExtractionRef session, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus MovieAudioExtractionFillBuffer(MovieAudioExtractionRef session, UInt32 *ioNumFrames, void *ioData, UInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetTrackSoundLocalizationSettings(Track theTrack, Handle *settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetTrackSoundLocalizationSettings(Track theTrack, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMovieVisualBrightness(Movie movie, Float32 brightness, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieVisualBrightness(Movie movie, Float32 *brightness, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieVisualContrast(Movie movie, Float32 contrast, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieVisualContrast(Movie movie, Float32 *contrast, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieVisualHue(Movie movie, Float32 hue, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieVisualHue(Movie movie, Float32 *hue, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SetMovieVisualSaturation(Movie movie, Float32 saturation, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetMovieVisualSaturation(Movie movie, Float32 *saturation, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTCopyMovieMetaData(Movie inMovie, QTMetaDataRef *outMetaData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTCopyTrackMetaData(Track inTrack, QTMetaDataRef *outMetaData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTCopyMediaMetaData(Media inMedia, QTMetaDataRef *outMetaData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTGetMovieErrorList(Movie theMovie, QTAtomContainer *errorList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTClearMovieErrorList(Movie theMovie) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTAddMovieError(Movie movieH, Component c, long errorCode, QTErrorReplacementPtr stringReplacements) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTAddMovieErrorWithFlags(Movie movieH, Component c, long errorCode, QTErrorReplacementPtr stringReplacements, long flags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTCountMovieErrorsOfType(Movie movieH, long errorType, long *count) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr AddEmptyTrackToMovie(Track srcTrack, Movie dstMovie, Handle dataRef, OSType dataRefType, Track *dstTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddClonedTrackToMovie(Track srcTrack, Movie dstMovie, long flags, Track *dstTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddTrackReference(Track theTrack, Track refTrack, OSType refType, long *addedIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteTrackReference(Track theTrack, OSType refType, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTrackReference(Track theTrack, Track refTrack, OSType refType, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetTrackReference(Track theTrack, OSType refType, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSType GetNextTrackReferenceType(Track theTrack, OSType refType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetTrackReferenceCount(Track theTrack, OSType refType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackLoadSettings(Track theTrack, TimeValue *preloadTime, TimeValue *preloadDuration, long *preloadFlags, long *defaultHints) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTrackLoadSettings(Track theTrack, TimeValue preloadTime, TimeValue preloadDuration, long preloadFlags, long defaultHints) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTrackGWorld(Track theTrack, CGrafPtr port, GDHandle gdh, TrackTransferUPP proc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetTrackDisplayRgn(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetTrackDisplayMatrix(Track theTrack, MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetTrackSeed(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetOriginalTrackEnabled(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetNextTrackForCompositing(Movie theMovie, Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track GetPrevTrackForCompositing(Movie theMovie, Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TrackCompositingChanged(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TrackIsActive(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTrackID(Track theTrack, long trackID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackIndReferenced(Track theTrack, OSType refType, long index, Track *referencingTrack, long *referencingIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackActiveSegment(Track theTrack, TimeValue *startTime, TimeValue *duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTrackPrecompositeFlags(Track theTrack, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTrackPrecompositeFlagsWithMask(Track theTrack, long flags, long flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackEditCount(Track theTrack, long *editCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackEditIndex(Track theTrack, TimeValue trackTime, long *editIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTrackEditInfo(Track theTrack, long editIndex, TimeValue *trackStartTime, TimeValue *editDuration, TimeValue *mediaTime, Fixed *editRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetTrackEditRate64(Track theTrack, TimeValue64 atTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 TrackTimeToMediaDisplayTime(TimeValue64 value, Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr MakeTrackTimeTable(Track trackH, long **offsets, TimeValue startTime, TimeValue endTime, TimeValue timeIncrement, short firstDataRefIndex, short lastDataRefIndex, long *retdataRefSkew) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeMediaTimeTable(Media theMedia, long **offsets, TimeValue startTime, TimeValue endTime, TimeValue timeIncrement, short firstDataRefIndex, short lastDataRefIndex, long *retdataRefSkew) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetMediaSeed(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetMediaPlayHints(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaDuration(Media theMedia, TimeValue64 duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaPreferredChunkSize(Media theMedia, long *maxChunkSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaPreferredChunkSize(Media theMedia, long maxChunkSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaInputMap(Media theMedia, QTAtomContainer *inputMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaInputMap(Media theMedia, QTAtomContainer inputMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaPropertyAtom(Media theMedia, QTAtomContainer *propertyAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaPropertyAtom(Media theMedia, QTAtomContainer propertyAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaDataRefAttributes(Media theMedia, short index, long dataRefAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMediaDefaultDataRefIndex(Media theMedia, short index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaSyncSampleCount(Media theMedia, long *syncCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaSampleReferences(Media theMedia, TimeValue time, TimeValue *sampleTime, SampleReferencePtr sampleRefs, long maxNumberOfSamples, long *numberOfSamples) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMediaSampleReferences64(Media theMedia, TimeValue time, TimeValue *sampleTime, SampleReference64Ptr sampleRefs, long maxNumberOfSamples, long *numberOfSamples) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SampleDescription **SampleDescriptionHandle;

extern OSErr AddMediaSampleReferences(Media theMedia, SampleDescriptionHandle sampleDescriptionH, long numberOfSamples, SampleReferencePtr sampleRefs, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMediaSampleReferences64(Media theMedia, SampleDescriptionHandle sampleDescriptionH, long numberOfSamples, SampleReference64Ptr sampleRefs, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddMediaSample2(Media theMedia, const UInt8 *dataIn, ByteCount size, TimeValue64 decodeDurationPerSample, TimeValue64 displayOffset, SampleDescriptionHandle sampleDescriptionH, ItemCount numberOfSamples, MediaSampleFlags sampleFlags, TimeValue64 *sampleDecodeTimeOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GetMediaSample2(Media theMedia, UInt8 *dataOut, ByteCount maxDataSize, ByteCount *size, TimeValue64 decodeTime, TimeValue64 *sampleDecodeTime, TimeValue64 *decodeDuration, TimeValue64 *displayOffset, SampleDescriptionHandle sampleDescriptionH, ItemCount *sampleDescriptionIndex, ItemCount maxNumberOfSamples, ItemCount *numberOfSamples, MediaSampleFlags *sampleFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr AddSampleTableToMedia(Media theMedia, QTSampleTableRef sampleTable, SInt64 startSampleNum, SInt64 numberOfSamples, TimeValue64 *sampleDecodeTimeOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr AddSampleTableEntriesToMedia(Media theMedia, QTSampleTableRef sampleTable, SInt64 startSampleNum, SInt64 numberOfSamples, TimeValue64 *sampleDecodeTimeOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr CopyMediaMutableSampleTable(Media theMedia, TimeValue64 startDecodeTime, TimeValue64 *sampleStartDecodeTime, SInt64 maxNumberOfSamples, TimeValue64 maxDecodeDuration, QTMutableSampleTableRef *outSampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableCreateMutable(CFAllocatorRef allocator, TimeScale timescale, void *hints, QTMutableSampleTableRef *newSampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern QTSampleTableRef QTSampleTableRetain(QTSampleTableRef sampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void QTSampleTableRelease(QTSampleTableRef sampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableCreateMutableCopy(CFAllocatorRef allocator, QTSampleTableRef sampleTable, void *hints, QTMutableSampleTableRef *newSampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID QTSampleTableGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableSetTimeScale(QTMutableSampleTableRef sampleTable, TimeScale newTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeScale QTSampleTableGetTimeScale(QTSampleTableRef sampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableGetPropertyInfo(QTSampleTableRef sampleTable, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableGetProperty(QTSampleTableRef sampleTable, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableSetProperty(QTSampleTableRef sampleTable, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt64 QTSampleTableGetNumberOfSamples(QTSampleTableRef sampleTable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableAddSampleDescription(QTMutableSampleTableRef sampleTable, SampleDescriptionHandle sampleDescriptionH, long mediaSampleDescriptionIndex, QTSampleDescriptionID *sampleDescriptionIDOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableCopySampleDescription(QTSampleTableRef sampleTable, QTSampleDescriptionID sampleDescriptionID, long *mediaSampleDescriptionIndexOut, SampleDescriptionHandle *sampleDescriptionHOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableAddSampleReferences(QTMutableSampleTableRef sampleTable, SInt64 dataOffset, ByteCount dataSize, TimeValue64 decodeDuration, TimeValue64 displayOffset, SInt64 numberOfSamples, MediaSampleFlags sampleFlags, QTSampleDescriptionID sampleDescriptionID, SInt64 *newSampleNumOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt64 QTSampleTableGetDataOffset(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ByteCount QTSampleTableGetDataSizePerSample(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 QTSampleTableGetDecodeDuration(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 QTSampleTableGetDisplayOffset(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern QTSampleDescriptionID QTSampleTableGetSampleDescriptionID(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern MediaSampleFlags QTSampleTableGetSampleFlags(QTSampleTableRef sampleTable, SInt64 sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSampleTableReplaceRange(QTMutableSampleTableRef sampleTable, SInt64 startSampleNum, SInt64 numberOfSamples, QTSampleTableRef sourceSampleTable, SInt64 sourceStartSampleNum, SInt64 sourceNumberOfSamples) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 GetMediaDecodeDuration(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 GetMediaAdvanceDecodeTime(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 GetMediaDisplayDuration(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 GetMediaDisplayStartTime(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 GetMediaDisplayEndTime(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr ExtendMediaDecodeDurationToDisplayEndTime(Media theMedia, Boolean *mediaChanged) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr AdjustMediaDisplayEndTimeToDecodeDuration(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void GetMediaNextInterestingDecodeTime(Media theMedia, short interestingTimeFlags, TimeValue64 decodeTime, Fixed rate, TimeValue64 *interestingDecodeTime, TimeValue64 *interestingDecodeDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void GetMediaNextInterestingDisplayTime(Media theMedia, short interestingTimeFlags, TimeValue64 displayTime, Fixed rate, TimeValue64 *interestingDisplayTime, TimeValue64 *interestingDisplayDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void SampleNumToMediaDecodeTime(Media theMedia, SInt64 logicalSampleNum, TimeValue64 *sampleDecodeTime, TimeValue64 *sampleDecodeDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void SampleNumToMediaDisplayTime(Media theMedia, SInt64 logicalSampleNum, TimeValue64 *sampleDisplayTime, TimeValue64 *sampleDisplayDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void MediaDecodeTimeToSampleNum(Media theMedia, TimeValue64 decodeTime, SInt64 *sampleNumOut, TimeValue64 *sampleDecodeTimeOut, TimeValue64 *sampleDecodeDurationOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void MediaDisplayTimeToSampleNum(Media theMedia, TimeValue64 displayTime, SInt64 *sampleNumOut, TimeValue64 *sampleDisplayTimeOut, TimeValue64 *sampleDisplayDurationOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean MediaContainsDisplayOffsets(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr AddMediaSampleFromEncodedFrame(Media theMedia, ICMEncodedFrameRef encodedFrame, TimeValue64 *sampleDecodeTimeOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GetMediaBoundaryTimes(Media theMedia, TimeValue *mediaStartTime, TimeValue *mediaEndTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr SetMediaBoundaryTimes(Media theMedia, TimeValue mediaStartTime, TimeValue mediaEndTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GetDataHandler(Handle dataRef, OSType dataHandlerSubType, long flags, Component *dataHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenADataHandler(Handle dataRef, OSType dataHandlerSubType, Handle anchorDataRef, OSType anchorDataRefType, TimeBase tb, long flags, ComponentInstance *dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BumpTrackSeed(Track theTrack) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BumpMediaSeed(Media theMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetMediaSampleSizes(Media theMedia, long startSampleNum, long numberOfSamples, long *sampleSizes) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef SoundDescription **SoundDescriptionHandle;

extern OSErr AddSoundDescriptionExtension(SoundDescriptionHandle desc, Handle extension, OSType idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSoundDescriptionExtension(SoundDescriptionHandle desc, Handle *extension, OSType idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveSoundDescriptionExtension(SoundDescriptionHandle desc, OSType idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CopyMovieUserData(Movie srcMovie, Movie dstMovie, OSType copyRule) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr CopyTrackUserData(Track srcTrack, Track dstTrack, OSType copyRule) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr CopyMediaUserData(Media srcMedia, Media dstMedia, OSType copyRule) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef UserDataRecord *UserData;

extern OSErr CopyUserData(UserData srcUserData, UserData dstUserData, OSType copyRule) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr PutUserData(UserData theUserData, void *data, OSType udType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetUserDataAtom(UserData theUserData, QTAtomContainer *userDataAtomContainer, OSType udType, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PutUserDataAtom(UserData theUserData, QTAtomContainer userDataAtomContainer, OSType udType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ConvertTimeToClockTime(TimeRecord *time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBaseOffsetTimeBase(TimeBase tb, TimeBase offsettb, const TimeRecord *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeBase GetTimeBaseMasterOffsetTimeBase(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTimeBasePrerollRate(TimeBase tb, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetTimeBasePrerollRate(TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 TimeBaseStatus;

extern OSErr GetTimeBaseRateChangeStatus(TimeBase tb, TimeScale scale, Fixed *rateChangedTo, TimeBaseStatus *flags, TimeRecord *rateChangeTimeBaseTime, TimeRecord *rateChangeClockTime, TimeRecord *currentClockTime) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void ConvertTimeAtRate1(TimeRecord *theTime, TimeBase newBase) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QueueSyncTask(void *task) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DequeueSyncTask(void *qElem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QueueSyncTaskOnTimeBaseThread(TimeBase tb, void *task) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr DequeueSyncTaskFromTimeBaseThread(TimeBase tb, void *qElem) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern TimeBase QTGetWallClockTimeBase(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QTTimeBaseGetPropertyInfo(TimeBase inTimeBase, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTTimeBaseGetProperty(TimeBase inTimeBase, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTTimeBaseSetProperty(TimeBase inTimeBase, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTGetTimeUntilNextTask(long *duration, long scale) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTInstallNextTaskNeededSoonerCallback(QTNextTaskNeededSoonerCallbackUPP callbackProc, TimeScale scale, unsigned long flags, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTUninstallNextTaskNeededSoonerCallback(QTNextTaskNeededSoonerCallbackUPP callbackProc, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern IdleManager QTIdleManagerOpen(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIdleManagerClose(IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIdleManagerGetNextIdleTime(IdleManager im, TimeRecord *nextIdle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIdleManagerSetNextIdleTime(IdleManager im, TimeRecord *nextIdle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIdleManagerSetNextIdleTimeNever(IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTIdleManagerSetNextIdleTimeNow(IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTIdleManagerSetNextIdleTimeDelta(IdleManager im, TimeValue duration, TimeScale scale) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTIdleManagerSetParent(IdleManager im, IdleManager parent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIdleManagerNeedsAnIdle(IdleManager im, Boolean *needsOne) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTBandwidthRequest(long priority, QTBandwidthReference *bwRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTBandwidthRequestForTimeBase(TimeBase tb, long priority, QTBandwidthNotificationUPP callback, void *refcon, QTBandwidthReference *bwRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTBandwidthRelease(QTBandwidthReference bwRef, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNewAtomContainer(QTAtomContainer *atomData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTDisposeAtomContainer(QTAtomContainer atomData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTAtomType QTGetNextChildType(QTAtomContainer container, QTAtom parentAtom, QTAtomType currentChildType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short QTCountChildrenOfType(QTAtomContainer container, QTAtom parentAtom, QTAtomType childType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNextChildAnyType(QTAtomContainer container, QTAtom parentAtom, QTAtom currentChild, QTAtom *nextChild) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTAtom QTFindChildByIndex(QTAtomContainer container, QTAtom parentAtom, QTAtomType atomType, short index, QTAtomID *id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTAtom QTFindChildByID(QTAtomContainer container, QTAtom parentAtom, QTAtomType atomType, QTAtomID id, short *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetAtomData(QTAtomContainer container, QTAtom atom, long dataSize, void *atomData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTCopyAtomDataToHandle(QTAtomContainer container, QTAtom atom, Handle targetHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTCopyAtomDataToPtr(QTAtomContainer container, QTAtom atom, Boolean sizeOrLessOK, long size, void *targetPtr, long *actualSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetAtomTypeAndID(QTAtomContainer container, QTAtom atom, QTAtomType *atomType, QTAtomID *id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTCopyAtom(QTAtomContainer container, QTAtom atom, QTAtomContainer *targetContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTLockContainer(QTAtomContainer container) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetAtomDataPtr(QTAtomContainer container, QTAtom atom, long *dataSize, Ptr *atomData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTUnlockContainer(QTAtomContainer container) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTInsertChild(QTAtomContainer container, QTAtom parentAtom, QTAtomType atomType, QTAtomID id, short index, long dataSize, void *data, QTAtom *newAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTInsertChildren(QTAtomContainer container, QTAtom parentAtom, QTAtomContainer childrenContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTRemoveAtom(QTAtomContainer container, QTAtom atom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTRemoveChildren(QTAtomContainer container, QTAtom atom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTReplaceAtom(QTAtomContainer targetContainer, QTAtom targetAtom, QTAtomContainer replacementContainer, QTAtom replacementAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSwapAtoms(QTAtomContainer container, QTAtom atom1, QTAtom atom2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetAtomID(QTAtomContainer container, QTAtom atom, QTAtomID newID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTAtom QTGetAtomParent(QTAtomContainer container, QTAtom childAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNewAlias(const FSRef *fileRef, AliasHandle *alias, Boolean minimal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNewDataReferenceFromFSRef(const FSRef *fileRef, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromFSRefCFString(const FSRef *directoryRef, CFStringRef fileName, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromFSRefUnicode(const FSRef *directoryRef, const UniChar *fileName, UniCharCount fileNameLength, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromFSSpec(const FSSpec *fsspec, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceWithDirectory(Handle inDataRef, OSType inDataRefType, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceWithDirectoryCFString(Handle inDataRef, OSType inDataRefType, CFStringRef targetName, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceWithDirectoryUnicode(Handle inDataRef, OSType inDataRefType, const UniChar *targetName, UniCharCount targetNameLength, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromFullPath(const char *fullPath, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef UInt32 QTPathStyle;

extern OSErr QTNewDataReferenceFromFullPathCFString(CFStringRef filePath, QTPathStyle pathStyle, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromFullPathUnicode(const UniChar *filePath, UniCharCount filePathLength, QTPathStyle pathStyle, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromRelativePath(Handle anchorDataRef, OSType anchorDataRefType, const char *relativePath, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTNewDataReferenceFromRelativePathCFString(Handle anchorDataRef, OSType anchorDataRefType, CFStringRef relativePath, QTPathStyle pathStyle, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTNewDataReferenceFromRelativePathUnicode(Handle anchorDataRef, OSType anchorDataRefType, const UniChar *relativePath, UniCharCount relativePathLength, QTPathStyle pathStyle, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr QTNewDataReferenceFromURL(const char *url, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromURLCFString(CFStringRef url, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromURLUnicode(const UniChar *url, UniCharCount urlLength, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTNewDataReferenceFromCFURL(CFURLRef url, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceDirectoryDataReference(Handle dataRef, OSType dataRefType, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceTargetName(Handle dataRef, OSType dataRefType, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceTargetNameCFString(Handle dataRef, OSType dataRefType, CFAllocatorRef allocator, CFStringRef *outTargetName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceTargetNameUnicode(Handle dataRef, OSType dataRefType, UniChar *outTargetName, UniCharCount outTargetNameBufferLength, UniCharCount *outTargetNameLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceFullPath(Handle dataRef, OSType dataRefType, char *outFullPath, UInt32 outFullPathBufferLength, UInt32 *outFullPathLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceFullPathCFString(Handle dataRef, OSType dataRefType, QTPathStyle style, CFStringRef *outPath) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataReferenceFullPathUnicode(Handle dataRef, OSType dataRefType, QTPathStyle style, UniChar *outFullPath, UniCharCount outFullPathBufferLength, UniCharCount *outFullPathLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerDirectoryDataReference(DataHandler dh, UInt32 flags, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerTargetName(DataHandler dh, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerTargetNameCFString(DataHandler dh, CFStringRef *fileName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerTargetNameUnicode(DataHandler dh, UniChar *outTargetName, UniCharCount outTargetNameBufferLength, UniCharCount *outTargetNameLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerFullPath(DataHandler dh, char *outFullPath, UInt32 outFullPathBufferLength, UInt32 *outFullPathLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerFullPathCFString(DataHandler dh, QTPathStyle style, CFStringRef *outPath) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetDataHandlerFullPathUnicode(DataHandler dh, QTPathStyle style, UniChar *outFullPath, UniCharCount outFullPathBufferLength, UniCharCount *outFullPathLength) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr NewSpriteWorld(SpriteWorld *newSpriteWorld, GWorldPtr destination, GWorldPtr spriteLayer, RGBColor *backgroundColor, GWorldPtr background) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeSpriteWorld(SpriteWorld theSpriteWorld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpriteWorldClip(SpriteWorld theSpriteWorld, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpriteWorldMatrix(SpriteWorld theSpriteWorld, const MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpriteWorldGraphicsMode(SpriteWorld theSpriteWorld, long mode, const RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpriteWorldIdle(SpriteWorld theSpriteWorld, long flagsIn, long *flagsOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InvalidateSpriteWorld(SpriteWorld theSpriteWorld, Rect *invalidArea) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpriteWorldHitTest(SpriteWorld theSpriteWorld, long flags, Point loc, Sprite *spriteHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpriteHitTest(Sprite theSprite, long flags, Point loc, Boolean *wasHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeAllSprites(SpriteWorld theSpriteWorld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpriteWorldFlags(SpriteWorld spriteWorld, long flags, long flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewSprite(Sprite *newSprite, SpriteWorld itsSpriteWorld, ImageDescriptionHandle idh, Ptr imageDataPtr, MatrixRecord *matrix, Boolean visible, short layer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeSprite(Sprite theSprite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvalidateSprite(Sprite theSprite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpriteProperty(Sprite theSprite, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSpriteProperty(Sprite theSprite, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*MCActionFilterProcPtr)(MovieController, SInt16*, void*);
typedef MCActionFilterProcPtr MCActionFilterUPP;
extern MCActionFilterUPP NewMCActionFilterUPP(MCActionFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMCActionFilterUPP(MCActionFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeMCActionFilterUPP(MovieController, SInt16*, void*, MCActionFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetActionFilter(MovieController mc, MCActionFilterUPP blob) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCAdjustCursor(MovieController mc, WindowRef w, Point where, long modifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef unsigned long MCInterfaceElement;

extern ComponentResult MCGetInterfaceElement(MovieController mc, MCInterfaceElement whichElement, void *element) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCAddMovieSegment(MovieController mc, Movie srcMovie, Boolean scaled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCTrimMovieSegment(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetIdleManager(MovieController mc, IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MCSetControllerCapabilities(MovieController mc, long flags, long flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MCGetDoActionsProc(MovieController mc, DoMCActionUPP *doMCActionProc, long *doMCActionRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCPtInController(MovieController mc, Point thePt, Boolean *inController) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCInvalidate(MovieController mc, WindowRef w, RgnHandle invalidRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCSetBadgePict(MovieController mc, PicHandle badge) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCDrawControllerWithCGContext(MovieController mc, CGContextRef ctx, CGRect bounds, Boolean resetCT) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult MCSetControllerNeedsDisplayCallback(MovieController mc, void *proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult MCSetViewTranslationCallback(MovieController mc, void *proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult MCTranslatePointInView(MovieController mc, Point *inOutPoint, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult MCHandleEvent(MovieController mc, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult MCRemoveAllMovies(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCRemoveAMovie(MovieController mc, Movie m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MCRemoveMovie(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long MCCountMovies(MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie MCGetIndMovie(MovieController mc, short index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MovieController MCNewControllerFromFile(FSSpec *fileSpec, WindowRef w, const Rect *movieRect, long someFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateMovieControl(WindowRef theWindow, Rect *localRect, Movie theMovie, UInt32 options, ControlRef *returnedControl) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIMovieViewCreate(Movie inMovie, OptionBits inAttributes, HIViewRef *outMovieView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Movie HIMovieViewGetMovie(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIMovieViewSetMovie(HIViewRef inView, Movie inMovie) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OptionBits HIMovieViewGetAttributes(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIMovieViewChangeAttributes(HIViewRef inView, OptionBits inAttributesToSet, OptionBits inAttributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern MovieController HIMovieViewGetMovieController(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern HISize HIMovieViewGetControllerBarSize(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIMovieViewPlay(HIViewRef movieView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIMovieViewPause(HIViewRef movieView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr BeginFullScreen(Ptr *restoreState, GDHandle whichGD, short *desiredWidth, short *desiredHeight, WindowRef *newWindow, RGBColor *eraseColor, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr EndFullScreen(Ptr fullState, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetEffectsList(QTAtomContainer *returnedList, long minSources, long maxSources, long getOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetEffectsListExtended(QTAtomContainer *returnedList, long minSources, long maxSources, long getOptions, OSType majorClass, OSType minorClass, QTEffectListFilterUPP filterProc, void *filterRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef long QTParameterDialogOptions;

extern OSErr QTCreateStandardParameterDialog(QTAtomContainer effectDesc, QTAtomContainer parameters, QTParameterDialogOptions dialogOptions, QTParameterDialog *createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTIsStandardParameterDialogEvent(EventRecord *pEvent, QTParameterDialog createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTDismissStandardParameterDialog(QTParameterDialog createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTStandardParameterDialogDoAction(QTParameterDialog createdDialog, long action, void *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetEffectSpeed(QTAtomContainer parameters, Fixed *pFPS) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeImageDescriptionForEffect(OSType effectType, ImageDescriptionHandle *idh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetMIMETypeInfo(const char *mimeStringStart, short mimeStringLength, OSType infoSelector, void *infoDataPtr, long *infoDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTRegisterAccessKey(Str255 accessKeyType, long flags, Handle accessKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTUnregisterAccessKey(Str255 accessKeyType, long flags, Handle accessKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetAccessKeys(Str255 accessKeyType, long flags, QTAtomContainer *keys) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTTextToNativeText(Handle theText, long encoding, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTRequestLicensedTechnology(OSType licensee, OSType technology, OSType featureFlags, void *token, long tokenLength, OSType *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTReleaseLicensedTechnology(OSType licensee, OSType technology, OSType featureFlags, void *token, long tokenLength, OSType *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTGetPixMapPtrRowBytes(PixMapPtr pm, long *rowBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long QTGetPixMapHandleRowBytes(PixMapHandle pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapPtrRowBytes(PixMapPtr pm, long rowBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapHandleRowBytes(PixMapHandle pm, long rowBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed QTGetPixMapPtrGammaLevel(PixMapPtr pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapPtrGammaLevel(PixMapPtr pm, Fixed gammaLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed QTGetPixMapHandleGammaLevel(PixMapHandle pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapHandleGammaLevel(PixMapHandle pm, Fixed gammaLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed QTGetPixMapPtrRequestedGammaLevel(PixMapPtr pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapPtrRequestedGammaLevel(PixMapPtr pm, Fixed requestedGammaLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed QTGetPixMapHandleRequestedGammaLevel(PixMapHandle pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSetPixMapHandleRequestedGammaLevel(PixMapHandle pm, Fixed requestedGammaLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetFileNameExtension(ConstStrFileNameParam fileName, OSType fileType, OSType *extension) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetQuickTimePreference(OSType preferenceType, QTAtomContainer *preferenceAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetQuickTimePreference(OSType preferenceType, QTAtomContainer preferenceAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetComponentPropertyInfo(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTGetComponentProperty(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTSetComponentProperty(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTAddComponentPropertyListener(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inDispatchProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr QTRemoveComponentPropertyListener(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inDispatchProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus QTComponentPropertyListenerCollectionCreate(CFAllocatorRef outAllocator, const QTComponentPropertyListenerFilterUPP inFilterProcUPP, const void *inFilterProcRefCon, QTComponentPropertyListenersRef *outCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus QTComponentPropertyListenerCollectionAddListener(QTComponentPropertyListenersRef inCollection, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inListenerProc, const void *inListenerProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus QTComponentPropertyListenerCollectionRemoveListener(QTComponentPropertyListenersRef inCollection, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inListenerProc, const void *inListenerProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus QTComponentPropertyListenerCollectionNotifyListeners(QTComponentPropertyListenersRef inCollection, ComponentInstance inNotifier, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, const void *inFilterProcRefCon, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean QTComponentPropertyListenerCollectionIsEmpty(QTComponentPropertyListenersRef inCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean QTComponentPropertyListenerCollectionHasListenersForProperty(QTComponentPropertyListenersRef inCollection, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

enum {
    kQTNativeDefaultPathStyle = -1,
    kQTPOSIXPathStyle = 0,
    kQTHFSPathStyle = 1,
    kQTWindowsPathStyle = 2,
};

enum {
    kParentAtomIsContainer = 0,
};

enum {
    kQTPropertyClass_Movie = 'mvie',
    kQTPropertyClass_MovieInstantiation = 'mins',
    kQTPropertyClass_DataLocation = 'dloc',
    kQTPropertyClass_Context = 'ctxt',
    kQTPropertyClass_Track = 'trak',
    kQTPropertyClass_Audio = 'audi',
    kQTPropertyClass_Visual = 'visu',
    kQTPropertyClass_NewMovieProperty = 'mprp',
    kQTPropertyClass_MovieAudioExtraction_Audio = 'xaud',
    kQTPropertyClass_MovieAudioExtraction_Movie = 'xmov',
};

enum {
    kQTMoviePropertyID_TimeScale = 'time',
    kQTMoviePropertyID_Duration = 'dura',
    kQTTrackPropertyID_MediaType = 'mtyp',
};

enum {
    kQTDataLocationPropertyID_DataReference = 'dref',
    kQTDataLocationPropertyID_CFStringNativePath = 'cfnp',
    kQTDataLocationPropertyID_CFStringPosixPath = 'cfpp',
    kQTDataLocationPropertyID_CFStringHFSPath = 'cfhp',
    kQTDataLocationPropertyID_CFStringWindowsPath = 'cfwp',
    kQTDataLocationPropertyID_CFURL = 'cfur',
    kQTDataLocationPropertyID_QTDataHandler = 'qtdh',
    kQTDataLocationPropertyID_Scrap = 'scrp',
    kQTDataLocationPropertyID_LegacyMovieResourceHandle = 'rezh',
    kQTDataLocationPropertyID_MovieUserProc = 'uspr',
    kQTDataLocationPropertyID_ResourceFork = 'rfrk',
    kQTDataLocationPropertyID_DataFork = 'dfrk',
};

enum {
    kQTMovieInstantiationPropertyID_DontResolveDataRefs = 'rdrn',
    kQTMovieInstantiationPropertyID_DontAskUnresolvedDataRefs = 'aurn',
    kQTMovieInstantiationPropertyID_DontAutoAlternates = 'aaln',
    kQTMovieInstantiationPropertyID_DontUpdateForeBackPointers = 'fbpn',
    kQTMovieInstantiationPropertyID_AsyncOK = 'asok',
    kQTMovieInstantiationPropertyID_IdleImportOK = 'imok',
    kQTMovieInstantiationPropertyID_DontAutoUpdateClock = 'aucl',
    kQTMovieInstantiationPropertyID_ResultDataLocationChanged = 'dlch',
};

enum {
    kQTNewMoviePropertyID_DefaultDataRef = 'ddrf',
    kQTNewMoviePropertyID_Active = 'actv',
    kQTNewMoviePropertyID_DontInteractWithUser = 'intn',
};

enum {
    kQTContextPropertyID_AudioContext = 'audi',
    kQTContextPropertyID_VisualContext = 'visu',
};

enum {
    kQTAudioPropertyID_Gain = 'gain',
    kQTAudioPropertyID_Mute = 'mute',
    kQTAudioPropertyID_Balance = 'bala',
};

typedef void (*QTVisualContextImageAvailableCallback)(QTVisualContextRef visualContext, const CVTimeStamp *timeStamp, void *refCon);

extern const CFStringRef kQTVisualContextTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextType_PixelBuffer AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextType_OpenGLTexture AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextTargetDimensionsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextTargetDimensions_WidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextTargetDimensions_HeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextWorkingColorSpaceKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextOutputColorSpaceKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextExpectedReadAheadKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kQTVisualContextPixelBufferAttributesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID QTVisualContextGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern QTVisualContextRef QTVisualContextRetain(QTVisualContextRef visualContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void QTVisualContextRelease(QTVisualContextRef visualContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTVisualContextSetAttribute(QTVisualContextRef visualContext, CFStringRef attributeKey, CFTypeRef attributeValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTVisualContextGetAttribute(QTVisualContextRef visualContext, CFStringRef attributeKey, CFTypeRef *attributeValueOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTVisualContextSetImageAvailableCallback(QTVisualContextRef visualContext, QTVisualContextImageAvailableCallback imageAvailableCallback, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean QTVisualContextIsNewImageAvailable(QTVisualContextRef visualContext, const CVTimeStamp *timeStamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTVisualContextCopyImageForTime(QTVisualContextRef visualContext, CFAllocatorRef allocator, const CVTimeStamp *timeStamp, CVImageBufferRef *newImage) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void QTVisualContextTask(QTVisualContextRef visualContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTPixelBufferContextCreate(CFAllocatorRef allocator, CFDictionaryRef attributes, QTVisualContextRef *newPixelBufferContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTOpenGLTextureContextCreate(CFAllocatorRef allocator, CGLContextObj cglContext, CGLPixelFormatObj cglPixelFormat, CFDictionaryRef attributes, QTVisualContextRef *newTextureContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef ComponentInstance MediaHandler;

extern ComponentResult Media3DGetNamedObjectList(MediaHandler mh, QTAtomContainer *objectList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetRendererList(MediaHandler mh, QTAtomContainer *rendererList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetCurrentGroup(MediaHandler mh, void *group) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DTranslateNamedObjectTo(MediaHandler mh, char *objectName, Fixed x, Fixed y, Fixed z) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DScaleNamedObjectTo(MediaHandler mh, char *objectName, Fixed xScale, Fixed yScale, Fixed zScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DRotateNamedObjectTo(MediaHandler mh, char *objectName, Fixed xDegrees, Fixed yDegrees, Fixed zDegrees) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DSetCameraData(MediaHandler mh, void *cameraData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetCameraData(MediaHandler mh, void *cameraData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DSetCameraAngleAspect(MediaHandler mh, QTFloatSingle fov, QTFloatSingle aspectRatioXToY) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetCameraAngleAspect(MediaHandler mh, QTFloatSingle *fov, QTFloatSingle *aspectRatioXToY) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DSetCameraRange(MediaHandler mh, void *tQ3CameraRange) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetCameraRange(MediaHandler mh, void *tQ3CameraRange) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult Media3DGetViewObject(MediaHandler mh, void *tq3viewObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTAudioContextRef QTAudioContextRetain(QTAudioContextRef audioContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void QTAudioContextRelease(QTAudioContextRef audioContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTAudioContextCreateForAudioDevice(CFAllocatorRef allocator, CFStringRef audioDeviceUID, CFDictionaryRef options, QTAudioContextRef *newAudioContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

enum {
    kQTMetaDataItemUninitialized = 0,
};

enum {
    kQTMetaDataStorageFormatWildcard = 0,
    kQTMetaDataStorageFormatQuickTime = 'mdta',
    kQTMetaDataStorageFormatiTunes = 'itms',
};

enum {
    kQTMetaDataKeyFormatWildcard = 0,
    kQTMetaDataKeyFormatQuickTime = 'mdta',
    kQTMetaDataKeyFormatiTunesLongForm = 'itlk',
    kQTMetaDataKeyFormatiTunesShortForm = 'itsk',
    kQTMetaDataKeyFormatCommon = 'comn',
};

enum {
    kQTMetaDataCommonKeyAuthor = 'auth',
    kQTMetaDataCommonKeyComment = 'cmmt',
    kQTMetaDataCommonKeyCopyright = 'cprt',
    kQTMetaDataCommonKeyDisplayName = 'name',
    kQTMetaDataCommonKeyInformation = 'info',
    kQTMetaDataCommonKeyKeywords = 'keyw',
    kQTMetaDataCommonKeyDescription = 'desc',
    kQTMetaDataCommonKeyFormat = 'frmt',
    kQTMetaDataCommonKeyContentIdentifier = 'cnid',
    kQTMetaDataCommonKeyAlbum = 'albm',
    kQTMetaDataCommonKeyArtist = 'arts',
    kQTMetaDataCommonKeyArtwork = 'artw',
    kQTMetaDataCommonKeyChapterName = 'chap',
    kQTMetaDataCommonKeyComposer = 'comp',
    kQTMetaDataCommonKeyDirector = 'dtor',
    kQTMetaDataCommonKeyProducer = 'prod',
    kQTMetaDataCommonKeyPublisher = 'publ',
    kQTMetaDataCommonKeySoftware = 'soft',
};

enum {
    kQTMetaDataTypeBinary = 0,
    kQTMetaDataTypeUTF8 = 1,
    kQTMetaDataTypeUTF16BE = 2,
    kQTMetaDataTypeMacEncodedText = 3,
    kQTMetaDataTypeSignedIntegerBE = 21,
    kQTMetaDataTypeUnsignedIntegerBE = 22,
    kQTMetaDataTypeFloat32BE = 23,
    kQTMetaDataTypeFloat64BE = 24,
};

enum {
    kPropertyClass_MetaData = 'meta',
    kQTMetaDataPropertyID_StorageFormats = 'fmts',
    kQTMetaDataPropertyID_OwnerType = 'ownt',
    kQTMetaDataPropertyID_Owner = 'ownr',
};

enum {
    kPropertyClass_MetaDataItem = 'mdit',
    kQTMetaDataItemPropertyID_Value = 'valu',
    kQTMetaDataItemPropertyID_DataType = 'dtyp',
    kQTMetaDataItemPropertyID_StorageFormat = 'sfmt',
    kQTMetaDataItemPropertyID_Key = 'key ',
    kQTMetaDataItemPropertyID_KeyFormat = 'keyf',
    kQTMetaDataItemPropertyID_Locale = 'loc ',
};

extern QTMetaDataRef QTMetaDataRetain(QTMetaDataRef inMetaData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void QTMetaDataRelease(QTMetaDataRef inMetaData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataCreateFromBuffer(const UInt8 *inBufferPtr, ByteCount inBufferSize, QTMetaDataRef *outMetaData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus QTMetaDataGetBytes(QTMetaDataRef inMetaData, ByteCount inBufferSize, UInt8 *inBufferPtr, ByteCount *outBufferSizeNeeded) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus QTMetaDataGetPropertyInfo(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetProperty(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataSetProperty(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataAddItem(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTMetaDataKeyFormat inKeyFormat, const UInt8 *inKeyPtr, ByteCount inKeySize, const UInt8 *inValuePtr, ByteCount inValueSize, UInt32 inDataType, QTMetaDataItem *outItem) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataSetItem(QTMetaDataRef inMetaData, QTMetaDataItem inItem, UInt8 *inValuePtr, ByteCount inValueSize, UInt32 inDataType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetNextItem(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTMetaDataItem inCurrentItem, QTMetaDataKeyFormat inKeyFormat, const UInt8 *inKeyPtr, ByteCount inKeySize, QTMetaDataItem *outNextItem) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataRemoveItem(QTMetaDataRef inMetaData, QTMetaDataItem inItem) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataRemoveItemsWithKey(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTMetaDataKeyFormat inKeyFormat, const UInt8 *inKeyPtr, ByteCount inKeySize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetItemValue(QTMetaDataRef inMetaData, QTMetaDataItem inItem, UInt8 *outValuePtr, ByteCount inValueSize, ByteCount *outActualSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetItemCountWithKey(QTMetaDataRef inMetaData, QTMetaDataStorageFormat inMetaDataFormat, QTMetaDataKeyFormat inKeyFormat, const UInt8 *inKeyPtr, ByteCount inKeySize, ItemCount *outCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetItemPropertyInfo(QTMetaDataRef inMetaData, QTMetaDataItem inItem, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataGetItemProperty(QTMetaDataRef inMetaData, QTMetaDataItem inItem, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTMetaDataSetItemProperty(QTMetaDataRef inMetaData, QTMetaDataItem inItem, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GenerateMovieApertureModeDimensions(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr GenerateTrackApertureModeDimensions(Track track) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr RemoveMovieApertureModeDimensions(Movie movie) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr RemoveTrackApertureModeDimensions(Track track) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr SetTrackApertureModeDimensionsUsingSampleDescription(Track track, SampleDescriptionHandle sampleDesc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef FourCharCode QTSoundDescriptionKind;

enum {
    kQTSoundDescriptionKind_Movie_Version1 = 'mvv1',
    kQTSoundDescriptionKind_Movie_Version2 = 'mvv2',
    kQTSoundDescriptionKind_Movie_LowestPossibleVersion = 'mvlo',
    kQTSoundDescriptionKind_Movie_AnyVersion = 'mvny',
};

extern OSStatus QTSoundDescriptionCreate(AudioStreamBasicDescription *inASBD, AudioChannelLayout *inLayout, ByteCount inLayoutSize, void *inMagicCookie, ByteCount inMagicCookieSize, QTSoundDescriptionKind inRequestedKind, SoundDescriptionHandle *outSoundDesc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSoundDescriptionConvert(QTSoundDescriptionKind fromKind, SoundDescriptionHandle fromDescription, QTSoundDescriptionKind toKind, SoundDescriptionHandle *toDescription) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSoundDescriptionGetPropertyInfo(SoundDescriptionHandle inDesc, QTPropertyClass inPropClass, QTPropertyID inPropID, QTPropertyValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSoundDescriptionGetProperty(SoundDescriptionHandle inDesc, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, QTPropertyValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus QTSoundDescriptionSetProperty(SoundDescriptionHandle inDesc, QTPropertyClass inPropClass, QTPropertyID inPropID, ByteCount inPropValueSize, ConstQTPropertyValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 QTSampleTableAttribute;

extern OSStatus QTSampleTableGetNextAttributeChange(QTSampleTableRef sampleTable, SInt64 startSampleNum, QTSampleTableAttribute attribute, SInt64 *sampleNumOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr ITextAddString(QTAtomContainer container, QTAtom parentAtom, RegionCode theRegionCode, ConstStr255Param theString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ITextRemoveString(QTAtomContainer container, QTAtom parentAtom, RegionCode theRegionCode, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ITextGetString(QTAtomContainer container, QTAtom parentAtom, RegionCode requestedRegion, RegionCode *foundRegion, StringPtr theString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MovieSearchText(Movie theMovie, Ptr text, long size, long searchFlags, Track *searchTrack, TimeValue *searchTime, long *searchOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTDoTweenPtr(QTTweener tween, TimeValue atTime, Ptr result, long resultSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTParseTextHREF(char *href, SInt32 hrefLen, QTAtomContainer inContainer, QTAtomContainer *outContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTGetConnectionSpeedFromPrefs(long *pConnectionSpeed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct QTScheduledBandwidthRecord {
    long recordSize;
    long priority;
    long dataRate;
    CompTimeValue startTime;
    CompTimeValue duration;
    CompTimeValue prerollDuration;
    TimeScale scale;
    TimeBase base;
};
#endif

typedef QTScheduledBandwidthRecord *QTScheduledBandwidthPtr;

extern OSErr QTScheduledBandwidthRequest(QTScheduledBandwidthPtr scheduleRec, QTBandwidthNotificationUPP notificationCallback, void *refcon, QTScheduledBandwidthReference *sbr, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTScheduledBandwidthRelease(QTScheduledBandwidthReference sbr, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueQTMLMutex *QTMLMutex;

extern QTMLMutex QTMLCreateMutex(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTMLDestroyMutex(QTMLMutex mu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTMLGrabMutex(QTMLMutex mu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTMLTryGrabMutex(QTMLMutex mu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTMLReturnMutex(QTMLMutex mu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTMLYieldCPU(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTMLYieldCPUTime(long milliSecs, unsigned long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CheckQuickTimeRegistration(void *registrationKey, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult VideoMediaResetStatistics(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult VideoMediaGetStatistics(MediaHandler mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult VideoMediaGetStallCount(MediaHandler mh, unsigned long *stalls) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult VideoMediaSetCodecParameter(MediaHandler mh, CodecType cType, OSType parameterID, long parameterChangeSeed, void *dataPtr, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult VideoMediaGetCodecParameter(MediaHandler mh, CodecType cType, OSType parameterID, Handle outParameterData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*TextMediaProcPtr)(Handle, Movie, SInt16*, SInt32);
typedef TextMediaProcPtr TextMediaUPP;
extern TextMediaUPP NewTextMediaUPP(TextMediaProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTextMediaUPP(TextMediaUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeTextMediaUPP(Handle, Movie, SInt16*, SInt32, TextMediaUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaSetTextProc(MediaHandler mh, TextMediaUPP TextProc, long refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaAddTextSample(MediaHandler mh, Ptr text, unsigned long size, short fontNumber, short fontSize, Style textFace, RGBColor *textColor, RGBColor *backColor, short textJustification, Rect *textBox, long displayFlags, TimeValue scrollDelay, short hiliteStart, short hiliteEnd, RGBColor *rgbHiliteColor, TimeValue duration, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaAddTESample(MediaHandler mh, TEHandle hTE, RGBColor *backColor, short textJustification, Rect *textBox, long displayFlags, TimeValue scrollDelay, short hiliteStart, short hiliteEnd, RGBColor *rgbHiliteColor, TimeValue duration, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaAddHiliteSample(MediaHandler mh, short hiliteStart, short hiliteEnd, RGBColor *rgbHiliteColor, TimeValue duration, TimeValue *sampleTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef TextDescription **TextDescriptionHandle;

extern ComponentResult TextMediaDrawRaw(MediaHandler mh, GWorldPtr gw, GDHandle gd, void *data, long dataSize, TextDescriptionHandle tdh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaSetTextProperty(MediaHandler mh, TimeValue atMediaTime, long propertyType, void *data, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaRawSetup(MediaHandler mh, GWorldPtr gw, GDHandle gd, void *data, long dataSize, TextDescriptionHandle tdh, TimeValue sampleDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaRawIdle(MediaHandler mh, GWorldPtr gw, GDHandle gd, TimeValue sampleTime, long flagsIn, long *flagsOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaGetTextProperty(MediaHandler mh, TimeValue atMediaTime, long propertyType, void *data, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaFindNextText(MediaHandler mh, Ptr text, long size, short findFlags, TimeValue startTime, TimeValue *foundTime, TimeValue *foundDuration, long *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaHiliteTextSample(MediaHandler mh, TimeValue sampleTime, short hiliteStart, short hiliteEnd, RGBColor *rgbHiliteColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextMediaSetTextSampleData(MediaHandler mh, void *data, OSType dataType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct QTRuntimeSpriteDescStruct {
    long version;
    QTAtomID spriteID;
    short imageIndex;
    MatrixRecord matrix;
    short visible;
    short layer;
    ModifierTrackGraphicsModeRecord graphicsMode;
    QTAtomID actionHandlingSpriteID;
};
#endif

typedef QTRuntimeSpriteDescStruct *QTRuntimeSpriteDescPtr;

extern ComponentResult SpriteMediaSetProperty(MediaHandler mh, short spriteIndex, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetProperty(MediaHandler mh, short spriteIndex, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaHitTestSprites(MediaHandler mh, long flags, Point loc, short *spriteHitIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaCountSprites(MediaHandler mh, short *numSprites) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaCountImages(MediaHandler mh, short *numImages) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetIndImageDescription(MediaHandler mh, short imageIndex, ImageDescriptionHandle imageDescription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetDisplayedSampleNumber(MediaHandler mh, long *sampleNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetSpriteName(MediaHandler mh, QTAtomID spriteID, Str255 spriteName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetImageName(MediaHandler mh, short imageIndex, Str255 imageName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaSetSpriteProperty(MediaHandler mh, QTAtomID spriteID, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetSpriteProperty(MediaHandler mh, QTAtomID spriteID, long propertyType, void *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaHitTestAllSprites(MediaHandler mh, long flags, Point loc, QTAtomID *spriteHitID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaHitTestOneSprite(MediaHandler mh, QTAtomID spriteID, long flags, Point loc, Boolean *wasHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaSpriteIndexToID(MediaHandler mh, short spriteIndex, QTAtomID *spriteID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaSpriteIDToIndex(MediaHandler mh, QTAtomID spriteID, short *spriteIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetSpriteActionsForQTEvent(MediaHandler mh, QTEventRecordPtr event, QTAtomID spriteID, QTAtomContainer *container, QTAtom *atom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaSetActionVariable(MediaHandler mh, QTAtomID variableID, const float *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetActionVariable(MediaHandler mh, QTAtomID variableID, float *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetIndImageProperty(MediaHandler mh, short imageIndex, long imagePropertyType, void *imagePropertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaNewSprite(MediaHandler mh, QTRuntimeSpriteDescPtr newSpriteDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaDisposeSprite(MediaHandler mh, QTAtomID spriteID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaSetActionVariableToString(MediaHandler mh, QTAtomID variableID, Ptr theCString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaGetActionVariableAsString(MediaHandler mh, QTAtomID variableID, Handle *theCString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SpriteMediaNewImage(MediaHandler mh, Handle dataRef, OSType dataRefType, QTAtomID desiredID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SpriteMediaDisposeImage(MediaHandler mh, short imageIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SpriteMediaImageIndexToID(MediaHandler mh, short imageIndex, QTAtomID *imageID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SpriteMediaImageIDToIndex(MediaHandler mh, QTAtomID imageID, short *imageIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult FlashMediaSetPan(MediaHandler mh, short xPercent, short yPercent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaSetZoom(MediaHandler mh, short factor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaSetZoomRect(MediaHandler mh, long left, long top, long right, long bottom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaGetRefConBounds(MediaHandler mh, long refCon, long *left, long *top, long *right, long *bottom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaGetRefConID(MediaHandler mh, long refCon, long *refConID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaIDToRefCon(MediaHandler mh, long refConID, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaGetDisplayedFrameNumber(MediaHandler mh, long *flashFrameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaFrameNumberToMovieTime(MediaHandler mh, long flashFrameNumber, TimeValue *movieTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaFrameLabelToMovieTime(MediaHandler mh, Ptr theLabel, TimeValue *movieTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaGetFlashVariable(MediaHandler mh, char *path, char *name, Handle *theVariableCStringOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaSetFlashVariable(MediaHandler mh, char *path, char *name, char *value, Boolean updateFocus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaDoButtonActions(MediaHandler mh, char *path, long buttonID, long transition) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FlashMediaGetSupportedSwfVersion(MediaHandler mh, unsigned char *swfVersion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaGetChildDoMCActionCallback(MediaHandler mh, DoMCActionUPP *doMCActionCallbackProc, long *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaGetDoMCActionCallback(MediaHandler mh, DoMCActionUPP *doMCActionCallbackProc, long *refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaGetCurrentMovieProperty(MediaHandler mh, OSType whichProperty, void *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaGetCurrentTrackProperty(MediaHandler mh, long trackID, OSType whichProperty, void *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaGetChildMovieDataReference(MediaHandler mh, QTAtomID dataRefID, short dataRefIndex, OSType *dataRefType, Handle *dataRef, QTAtomID *dataRefIDOut, short *dataRefIndexOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaSetChildMovieDataReference(MediaHandler mh, QTAtomID dataRefID, OSType dataRefType, Handle dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieMediaLoadChildMovieFromDataReference(MediaHandler mh, QTAtomID dataRefID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*AudioContextInsertProcessDataCallback)(void *inUserData, AudioUnitRenderActionFlags *ioRenderFlags, const AudioTimeStamp *inTimeStamp, UInt32 inNumberFrames, AudioBufferList *inInputData, AudioBufferList *outOutputData);

typedef OSStatus (*AudioContextInsertResetCallback)(void *inUserData, Float64 inSampleRate, UInt32 inMaxFramesPerSlice, Float64 *outLatency, Float64 *outTailTime);

typedef OSStatus (*AudioContextInsertFinalizeCallback)(void *inUserData);

struct QTAudioContextInsertRegistryInfo {
    void *userData;
    UInt32 inputChannelLayoutSize;
    AudioChannelLayout *inputChannelLayout;
    UInt32 outputChannelLayoutSize;
    AudioChannelLayout *outputChannelLayout;
    AudioContextInsertProcessDataCallback processDataCallback;
    AudioContextInsertResetCallback resetCallback;
    AudioContextInsertFinalizeCallback finalizeCallback;
};

typedef QTAudioContextInsertRegistryInfo *QTAudioContextInsertRegistryInfoRef;

extern OSStatus QTAudioContextRegisterInsert(QTAudioContextRef inAudioContext, UInt32 inRegistryInfoSize, QTAudioContextInsertRegistryInfoRef inRegistryInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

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

struct MediaRecord {
    SInt32 data[1];
};

struct UserDataRecord {
    SInt32 data[1];
};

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

typedef MovieRgnCoverProcPtr MovieRgnCoverProc;

typedef Component MediaHandlerComponent;

typedef Component DataHandlerComponent;

typedef ComponentResult HandlerError;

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
