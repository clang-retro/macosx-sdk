/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/QuickTimeComponents*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __QUICKTIMECOMPONENTS__
#define __QUICKTIMECOMPONENTS__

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

typedef struct VDGammaRecord VDGammaRecord;
typedef struct seqGrabFrameInfo seqGrabFrameInfo;
typedef struct SGDeviceName SGDeviceName;
typedef struct SGDeviceListRecord SGDeviceListRecord;
typedef struct SGCompressInfo SGCompressInfo;
typedef struct VideoBottles VideoBottles;
typedef struct DigitizerInfo DigitizerInfo;
typedef struct VdigBufferRec VdigBufferRec;
typedef struct VdigBufferRecList VdigBufferRecList;
typedef struct VDCompressionList VDCompressionList;
typedef struct SCSpatialSettings SCSpatialSettings;
typedef struct SCTemporalSettings SCTemporalSettings;
typedef struct SCDataRateSettings SCDataRateSettings;
typedef struct SCExtendedProcs SCExtendedProcs;
typedef struct SCParams SCParams;

struct VDGammaRecord {
    Ptr csGTable;
};

typedef VDGammaRecord *VDGamRecPtr;

extern QTCallBack ClockNewCallBack(ComponentInstance aClock, TimeBase tb, SInt16 callBackType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockDisposeCallBack(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockCallMeWhen(ComponentInstance aClock, QTCallBack cb, SInt32 param1, SInt32 param2, SInt32 param3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockCancelCallBack(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockRateChanged(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockTimeChanged(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockSetTimeBase(ComponentInstance clock, TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockStartStopChanged(ComponentInstance aClock, QTCallBack cb, Boolean startChanged, Boolean stopChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kClockGetTimeSelect = 1,
    kClockNewCallBackSelect = 2,
    kClockDisposeCallBackSelect = 3,
    kClockCallMeWhenSelect = 4,
    kClockCancelCallBackSelect = 5,
    kClockRateChangedSelect = 6,
    kClockTimeChangedSelect = 7,
    kClockSetTimeBaseSelect = 8,
    kClockStartStopChangedSelect = 9,
    kClockGetRateSelect = 10,
};

typedef ComponentInstance SeqGrabComponent;

typedef ComponentInstance SGChannel;

enum {
    seqGrabToDisk = 1,
    seqGrabToMemory = 2,
    seqGrabDontUseTempMemory = 4,
    seqGrabAppendToFile = 8,
    seqGrabDontAddMovieResource = 16,
    seqGrabDontMakeMovie = 32,
};

typedef UInt32 SeqGrabDataOutputEnum;

enum {
    seqGrabRecord = 1,
    seqGrabPreview = 2,
    seqGrabPlayDuringRecord = 4,
};

typedef UInt32 SeqGrabUsageEnum;

enum {
    seqGrabHasBounds = 1,
    seqGrabHasVolume = 2,
    seqGrabHasDiscreteSamples = 4,
};

typedef UInt32 SeqGrabChannelInfoEnum;

struct seqGrabFrameInfo {
    SInt32 frameOffset;
    SInt32 frameTime;
    SInt32 frameSize;
    SGChannel frameChannel;
    SInt32 frameRefCon;
};

enum {
    grabPictOffScreen = 1,
    grabPictIgnoreClip = 2,
};

typedef OSErr (*SGDataProcPtr)(SGChannel, Ptr, SInt32, SInt32*, SInt32, TimeValue, SInt16, SInt32);
typedef SGDataProcPtr SGDataUPP;
extern SGDataUPP NewSGDataUPP(SGDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGDataUPP(SGDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeSGDataUPP(SGChannel, Ptr, SInt32, SInt32*, SInt32, TimeValue, SInt16, SInt32, SGDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SGDataProcPtr SGDataProc;

struct SGDeviceName {
    Str63 name;
    Handle icon;
    SInt32 flags;
    SInt32 refCon;
    SInt32 reserved;
};

struct SGDeviceListRecord {
    SInt16 count;
    SInt16 selectedIndex;
    SInt32 reserved;
    SGDeviceName entry[1];
};

typedef struct SGDeviceListRecord *SGDeviceListPtr;

typedef struct SGDeviceListRecord **SGDeviceList;

enum {
    seqGrabWriteAppend = 0,
    seqGrabWriteReserve = 1,
    seqGrabWriteFill = 2,
};

enum {
    seqGrabUnpause = 0,
    seqGrabPause = 1,
    seqGrabPauseForMenu = 3,
};

enum {
    channelFlagDontOpenResFile = 2,
    channelFlagHasDependency = 4,
};

typedef Boolean (*SGModalFilterProcPtr)(DialogPtr, EventRecord*, SInt16*, SInt32);
typedef SGModalFilterProcPtr SGModalFilterUPP;
extern SGModalFilterUPP NewSGModalFilterUPP(SGModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGModalFilterUPP(SGModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSGModalFilterUPP(DialogPtr, EventRecord*, SInt16*, SInt32, SGModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGInitialize(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetDataOutput(SeqGrabComponent s, FSSpec *movieFile, SInt32 whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataOutput(SeqGrabComponent s, FSSpec *movieFile, SInt32 *whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetGWorld(SeqGrabComponent s, CGrafPtr gp, GDHandle gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetGWorld(SeqGrabComponent s, CGrafPtr *gp, GDHandle *gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGNewChannel(SeqGrabComponent s, OSType channelType, SGChannel *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisposeChannel(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStartPreview(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStartRecord(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGIdle(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStop(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPause(SeqGrabComponent s, Byte pause) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPrepare(SeqGrabComponent s, Boolean prepareForPreview, Boolean prepareForRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGRelease(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie SGGetMovie(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetMaximumRecordTime(SeqGrabComponent s, UInt32 ticks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetMaximumRecordTime(SeqGrabComponent s, UInt32 *ticks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetStorageSpaceRemaining(SeqGrabComponent s, UInt32 *bytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetTimeRemaining(SeqGrabComponent s, SInt32 *ticksLeft) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabPict(SeqGrabComponent s, PicHandle *p, const Rect *bounds, SInt16 offscreenDepth, SInt32 grabPictFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetLastMovieResID(SeqGrabComponent s, SInt16 *resID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetFlags(SeqGrabComponent s, SInt32 sgFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetFlags(SeqGrabComponent s, SInt32 *sgFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetDataProc(SeqGrabComponent sg, SGDataProc proc, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGNewChannelFromComponent(SeqGrabComponent s, SGChannel *newChannel, Component sgChannelComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisposeDeviceList(SeqGrabComponent s, SGDeviceList list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAppendDeviceListToMenu(SeqGrabComponent s, SGDeviceList list, MenuHandle mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSettings(SeqGrabComponent s, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetSettings(SeqGrabComponent s, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetIndChannel(SeqGrabComponent s, SInt16 index, SGChannel *ref, OSType *chanType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGUpdate(SeqGrabComponent s, RgnHandle updateRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetPause(SeqGrabComponent s, Byte *paused) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSettingsDialog(SeqGrabComponent s, SGChannel c, SInt16 numPanels, Component *panelList, SInt32 flags, SGModalFilterProcPtr proc, SInt32 procRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetAlignmentProc(SeqGrabComponent s, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelSettings(SeqGrabComponent s, SGChannel c, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelSettings(SeqGrabComponent s, SGChannel c, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGWriteMovieData(SeqGrabComponent s, SGChannel c, Ptr p, SInt32 len, SInt32 *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddFrameReference(SeqGrabComponent s, seqGrabFrameInfo *frameInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetNextFrameReference(SeqGrabComponent s, seqGrabFrameInfo *frameInfo, TimeValue *frameDuration, SInt32 *frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetTimeBase(SeqGrabComponent s, TimeBase *tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSortDeviceList(SeqGrabComponent s, SGDeviceList list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddMovieData(SeqGrabComponent s, SGChannel c, Ptr p, SInt32 len, SInt32 *offset, SInt32 chRefCon, TimeValue time, SInt16 writeType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChangedSource(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelUsage(SGChannel c, SInt32 usage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelUsage(SGChannel c, SInt32 *usage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelBounds(SGChannel c, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelBounds(SGChannel c, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelVolume(SGChannel c, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelVolume(SGChannel c, SInt16 *volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelInfo(SGChannel c, SInt32 *channelInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelPlayFlags(SGChannel c, SInt32 playFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelPlayFlags(SGChannel c, SInt32 *playFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelMaxFrames(SGChannel c, SInt32 frameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelMaxFrames(SGChannel c, SInt32 *frameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelRefCon(SGChannel c, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelClip(SGChannel c, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelClip(SGChannel c, RgnHandle *theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelSampleDescription(SGChannel c, Handle sampleDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelDeviceList(SGChannel c, SInt32 selectionFlags, SGDeviceList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelDevice(SGChannel c, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelMatrix(SGChannel c, const MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelMatrix(SGChannel c, MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelTimeScale(SGChannel c, TimeScale *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGInitChannel(SGChannel c, SeqGrabComponent owner) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGWriteSamples(SGChannel c, Movie m, AliasHandle theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataRate(SGChannel c, SInt32 *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAlignChannelRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelCanRun(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelInstall(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelEvent(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset, EventRecord *theEvent, SInt16 *itemHit, Boolean *handled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelItem(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset, SInt16 itemNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelRemove(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetGrabber(SeqGrabComponent s, SeqGrabComponent sg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetResFile(SeqGrabComponent s, SInt16 resRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelGetSettings(SeqGrabComponent s, SGChannel c, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetSettings(SeqGrabComponent s, SGChannel c, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelValidateInput(SeqGrabComponent s, Boolean *ok) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SGCompressInfo {
    Ptr buffer;
    UInt32 bufferSize;
    UInt8 similarity;
    UInt8 reserved;
};

typedef ComponentResult (*GrabProcPtr)(SGChannel, SInt16, SInt32);
typedef GrabProcPtr GrabUPP;

typedef GrabProcPtr GrabProc;

typedef ComponentResult (*GrabCompleteProcPtr)(SGChannel, SInt16, Boolean*, SInt32);
typedef GrabCompleteProcPtr GrabCompleteUPP;

typedef GrabCompleteProcPtr GrabCompleteProc;

typedef ComponentResult (*DisplayProcPtr)(SGChannel, SInt16, MatrixRecord*, RgnHandle, SInt32);
typedef DisplayProcPtr DisplayUPP;

typedef DisplayProcPtr DisplayProc;

typedef ComponentResult (*CompressProcPtr)(SGChannel, SInt16, SInt32);
typedef CompressProcPtr CompressUPP;

typedef CompressProcPtr CompressProc;

typedef ComponentResult (*CompressCompleteProcPtr)(SGChannel, SInt16, Boolean*, SGCompressInfo*, SInt32);
typedef CompressCompleteProcPtr CompressCompleteUPP;

typedef CompressCompleteProcPtr CompressCompleteProc;

typedef ComponentResult (*AddFrameProcPtr)(SGChannel, SInt16, TimeValue, TimeScale, const SGCompressInfo*, SInt32);
typedef AddFrameProcPtr AddFrameUPP;

typedef AddFrameProcPtr AddFrameProc;

typedef ComponentResult (*TransferFrameProcPtr)(SGChannel, SInt16, MatrixRecord*, RgnHandle, SInt32);
typedef TransferFrameProcPtr TransferFrameUPP;

typedef TransferFrameProcPtr TransferFrameProc;

typedef ComponentResult (*GrabCompressCompleteProcPtr)(SGChannel, Boolean*, SGCompressInfo*, TimeRecord*, SInt32);
typedef GrabCompressCompleteProcPtr GrabCompressCompleteUPP;

typedef GrabCompressCompleteProcPtr GrabCompressCompleteProc;

typedef ComponentResult (*DisplayCompressProcPtr)(SGChannel, Ptr, ImageDescriptionHandle, MatrixRecord*, RgnHandle, SInt32);
typedef DisplayCompressProcPtr DisplayCompressUPP;

typedef DisplayCompressProcPtr DisplayCompressProc;

struct VideoBottles {
    SInt16 procCount;
    GrabProc grabProc;
    GrabCompleteProc grabCompleteProc;
    DisplayProc displayProc;
    CompressProc compressProc;
    CompressCompleteProc compressCompleteProc;
    AddFrameProc addFrameProc;
    TransferFrameProc transferFrameProc;
    GrabCompressCompleteProc grabCompressCompleteProc;
    DisplayCompressProc displayCompressProc;
};

extern ComponentResult SGGetSrcVideoBounds(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoCompressorType(SGChannel c, OSType *compressorType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoCompressorType(SGChannel c, OSType compressorType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoCompressor(SGChannel c, SInt16 depth, CompressorComponent compressor, CodecQ spatialQuality, CodecQ temporalQuality, SInt32 keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoCompressor(SGChannel c, SInt16 *depth, CompressorComponent *compressor, CodecQ *spatialQuality, CodecQ *temporalQuality, SInt32 *keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance SGGetVideoDigitizerComponent(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoDigitizerComponent(SGChannel c, ComponentInstance vdig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGVideoDigitizerChanged(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoBottlenecks(SGChannel c, VideoBottles *vb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoBottlenecks(SGChannel c, VideoBottles *vb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabFrame(SGChannel c, SInt16 bufferNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabFrameComplete(SGChannel c, SInt16 bufferNum, Boolean *done) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisplayFrame(SGChannel c, SInt16 bufferNum, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGCompressFrame(SGChannel c, SInt16 bufferNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGCompressFrameComplete(SGChannel c, SInt16 bufferNum, Boolean *done, SGCompressInfo *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddFrame(SGChannel c, SInt16 bufferNum, TimeValue atTime, TimeScale scale, const SGCompressInfo *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGTransferFrameForCompress(SGChannel c, SInt16 bufferNum, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetCompressBuffer(SGChannel c, SInt16 depth, const Rect *compressSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetCompressBuffer(SGChannel c, SInt16 *depth, Rect *compressSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetBufferInfo(SGChannel c, SInt16 bufferNum, PixMapHandle *bufferPM, Rect *bufferRect, GWorldPtr *compressBuffer, Rect *compressBufferRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetUseScreenBuffer(SGChannel c, Boolean useScreenBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetUseScreenBuffer(SGChannel c, Boolean *useScreenBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabCompressComplete(SGChannel c, Boolean *done, SGCompressInfo *ci, TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisplayCompress(SGChannel c, Ptr dataPtr, ImageDescriptionHandle desc, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetFrameRate(SGChannel c, Fixed frameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetFrameRate(SGChannel c, Fixed *frameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputDriver(SGChannel c, const UInt8 *driverName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SGGetSoundInputDriver(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSoundInputDriverChanged(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundRecordChunkSize(SGChannel c, SInt32 seconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SGGetSoundRecordChunkSize(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputRate(SGChannel c, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed SGGetSoundInputRate(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputParameters(SGChannel c, SInt16 sampleSize, SInt16 numChannels, OSType compressionType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetSoundInputParameters(SGChannel c, SInt16 *sampleSize, SInt16 *numChannels, OSType *compressionType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kSGInitializeSelect = 1,
    kSGSetDataOutputSelect = 2,
    kSGGetDataOutputSelect = 3,
    kSGSetGWorldSelect = 4,
    kSGGetGWorldSelect = 5,
    kSGNewChannelSelect = 6,
    kSGDisposeChannelSelect = 7,
    kSGStartPreviewSelect = 16,
    kSGStartRecordSelect = 17,
    kSGIdleSelect = 18,
    kSGStopSelect = 19,
    kSGPauseSelect = 20,
    kSGPrepareSelect = 21,
    kSGReleaseSelect = 22,
    kSGGetMovieSelect = 23,
    kSGSetMaximumRecordTimeSelect = 24,
    kSGGetMaximumRecordTimeSelect = 25,
    kSGGetStorageSpaceRemainingSelect = 26,
    kSGGetTimeRemainingSelect = 27,
    kSGGrabPictSelect = 28,
    kSGGetLastMovieResIDSelect = 29,
    kSGSetFlagsSelect = 30,
    kSGGetFlagsSelect = 31,
    kSGSetDataProcSelect = 32,
    kSGNewChannelFromComponentSelect = 33,
    kSGDisposeDeviceListSelect = 34,
    kSGAppendDeviceListToMenuSelect = 35,
    kSGSetSettingsSelect = 36,
    kSGGetSettingsSelect = 37,
    kSGGetIndChannelSelect = 38,
    kSGUpdateSelect = 39,
    kSGGetPauseSelect = 40,
    kSGSettingsDialogSelect = 41,
    kSGGetAlignmentProcSelect = 42,
    kSGSetChannelSettingsSelect = 43,
    kSGGetChannelSettingsSelect = 44,
    kSGWriteMovieDataSelect = 256,
    kSGAddFrameReferenceSelect = 257,
    kSGGetNextFrameReferenceSelect = 258,
    kSGGetTimeBaseSelect = 259,
    kSGSortDeviceListSelect = 260,
    kSGAddMovieDataSelect = 261,
    kSGChangedSourceSelect = 262,
    kSGCSetChannelUsageSelect = 128,
    kSGCGetChannelUsageSelect = 129,
    kSGCSetChannelBoundsSelect = 130,
    kSGCGetChannelBoundsSelect = 131,
    kSGCSetChannelVolumeSelect = 132,
    kSGCGetChannelVolumeSelect = 133,
    kSGCGetChannelInfoSelect = 134,
    kSGCSetChannelPlayFlagsSelect = 135,
    kSGCGetChannelPlayFlagsSelect = 136,
    kSGCSetChannelMaxFramesSelect = 137,
    kSGCGetChannelMaxFramesSelect = 138,
    kSGCSetChannelRefConSelect = 139,
    kSGCSetChannelClipSelect = 140,
    kSGCGetChannelClipSelect = 141,
    kSGCGetChannelSampleDescriptionSelect = 142,
    kSGCGetChannelDeviceListSelect = 143,
    kSGCSetChannelDeviceSelect = 144,
    kSGCSetChannelMatrixSelect = 145,
    kSGCGetChannelMatrixSelect = 146,
    kSGCGetChannelTimeScaleSelect = 147,
    kSGCInitChannelSelect = 384,
    kSGCWriteSamplesSelect = 385,
    kSGCGetDataRateSelect = 386,
    kSGCAlignChannelRectSelect = 387,
    kSGCPanelGetDitlSelect = 512,
    kSGCPanelCanRunSelect = 514,
    kSGCPanelInstallSelect = 515,
    kSGCPanelEventSelect = 516,
    kSGCPanelItemSelect = 517,
    kSGCPanelRemoveSelect = 518,
    kSGCPanelSetGrabberSelect = 519,
    kSGCPanelSetResFileSelect = 520,
    kSGCPanelGetSettingsSelect = 521,
    kSGCPanelSetSettingsSelect = 522,
    kSGCPanelValidateInputSelect = 523,
    kSGCGetSrcVideoBoundsSelect = 256,
    kSGCSetVideoRectSelect = 257,
    kSGCGetVideoRectSelect = 258,
    kSGCGetVideoCompressorTypeSelect = 259,
    kSGCSetVideoCompressorTypeSelect = 260,
    kSGCSetVideoCompressorSelect = 261,
    kSGCGetVideoCompressorSelect = 262,
    kSGCGetVideoDigitizerComponentSelect = 263,
    kSGCSetVideoDigitizerComponentSelect = 264,
    kSGCVideoDigitizerChangedSelect = 265,
    kSGCSetVideoBottlenecksSelect = 266,
    kSGCGetVideoBottlenecksSelect = 267,
    kSGCGrabFrameSelect = 268,
    kSGCGrabFrameCompleteSelect = 269,
    kSGCDisplayFrameSelect = 270,
    kSGCCompressFrameSelect = 271,
    kSGCCompressFrameCompleteSelect = 272,
    kSGCAddFrameSelect = 273,
    kSGCTransferFrameForCompressSelect = 274,
    kSGCSetCompressBufferSelect = 275,
    kSGCGetCompressBufferSelect = 276,
    kSGCGetBufferInfoSelect = 277,
    kSGCSetUseScreenBufferSelect = 278,
    kSGCGetUseScreenBufferSelect = 279,
    kSGCGrabCompressCompleteSelect = 280,
    kSGCDisplayCompressSelect = 281,
    kSGCSetFrameRateSelect = 282,
    kSGCGetFrameRateSelect = 283,
    kSGCSetSoundInputDriverSelect = 256,
    kSGCGetSoundInputDriverSelect = 257,
    kSGCSoundInputDriverChangedSelect = 258,
    kSGCSetSoundRecordChunkSizeSelect = 259,
    kSGCGetSoundRecordChunkSizeSelect = 260,
    kSGCSetSoundInputRateSelect = 261,
    kSGCGetSoundInputRateSelect = 262,
    kSGCSetSoundInputParametersSelect = 263,
    kSGCGetSoundInputParametersSelect = 264,
};

typedef ComponentInstance VideoDigitizerComponent;

typedef ComponentResult VideoDigitizerError;

struct DigitizerInfo {
    SInt16 vdigType;
    SInt32 inputCapabilityFlags;
    SInt32 outputCapabilityFlags;
    SInt32 inputCurrentFlags;
    SInt32 outputCurrentFlags;
    SInt16 slot;
    GDHandle gdh;
    GDHandle maskgdh;
    SInt16 minDestHeight;
    SInt16 minDestWidth;
    SInt16 maxDestHeight;
    SInt16 maxDestWidth;
    SInt16 blendLevels;
    SInt32 reserved;
};

struct VdigBufferRec {
    PixMapHandle dest;
    Point location;
    SInt32 reserved;
};

struct VdigBufferRecList {
    SInt16 count;
    MatrixRecordPtr matrix;
    RgnHandle mask;
    VdigBufferRec list[1];
};

typedef VdigBufferRecList *VdigBufferRecListPtr;

typedef VdigBufferRecList **VdigBufferRecListHandle;

typedef void (*VdigIntProcPtr)(SInt32, SInt32);
typedef VdigIntProcPtr VdigIntUPP;
extern VdigIntUPP NewVdigIntUPP(VdigIntProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeVdigIntUPP(VdigIntUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeVdigIntUPP(SInt32, SInt32, VdigIntUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef VdigIntProcPtr VdigIntProc;

struct VDCompressionList {
    CodecComponent codec;
    CodecType cType;
    Str63 typeName;
    Str63 name;
    SInt32 formatFlags;
    SInt32 compressFlags;
    SInt32 reserved;
};

typedef struct VDCompressionList *VDCompressionListPtr;

typedef struct VDCompressionList **VDCompressionListHandle;

enum {
    dmaDepth1 = 1,
    dmaDepth2 = 2,
    dmaDepth4 = 4,
    dmaDepth8 = 8,
    dmaDepth16 = 16,
    dmaDepth32 = 32,
    dmaDepth2Gray = 64,
    dmaDepth4Gray = 128,
    dmaDepth8Gray = 256,
};

extern VideoDigitizerError VDGetMaxSrcRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *maxSrcRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetActiveSrcRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *activeSrcRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetDigitizerRect(VideoDigitizerComponent ci, Rect *digitizerRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDigitizerRect(VideoDigitizerComponent ci, Rect *digitizerRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetVBlankRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *vBlankRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaskPixMap(VideoDigitizerComponent ci, PixMapHandle maskPixMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPlayThruDestination(VideoDigitizerComponent ci, PixMapHandle *dest, Rect *destRect, MatrixRecord *m, RgnHandle *mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDUseThisCLUT(VideoDigitizerComponent ci, CTabHandle colorTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputGammaValue(VideoDigitizerComponent ci, Fixed channel1, Fixed channel2, Fixed channel3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputGammaValue(VideoDigitizerComponent ci, Fixed *channel1, Fixed *channel2, Fixed *channel3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetBrightness(VideoDigitizerComponent ci, UInt16 *brightness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetBrightness(VideoDigitizerComponent ci, UInt16 *brightness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetContrast(VideoDigitizerComponent ci, UInt16 *contrast) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetHue(VideoDigitizerComponent ci, UInt16 *hue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetSharpness(VideoDigitizerComponent ci, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetSaturation(VideoDigitizerComponent ci, UInt16 *saturation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetContrast(VideoDigitizerComponent ci, UInt16 *contrast) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetHue(VideoDigitizerComponent ci, UInt16 *hue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSharpness(VideoDigitizerComponent ci, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSaturation(VideoDigitizerComponent ci, UInt16 *saturation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGrabOneFrame(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaxAuxBuffer(VideoDigitizerComponent ci, PixMapHandle *pm, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDigitizerInfo(VideoDigitizerComponent ci, DigitizerInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCurrentFlags(VideoDigitizerComponent ci, SInt32 *inputCurrentFlag, SInt32 *outputCurrentFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetKeyColor(VideoDigitizerComponent ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetKeyColor(VideoDigitizerComponent ci, SInt32 *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDAddKeyColor(VideoDigitizerComponent ci, SInt32 *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetNextKeyColor(VideoDigitizerComponent ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetKeyColorRange(VideoDigitizerComponent ci, RGBColor *minRGB, RGBColor *maxRGB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetKeyColorRange(VideoDigitizerComponent ci, RGBColor *minRGB, RGBColor *maxRGB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetDigitizerUserInterrupt(VideoDigitizerComponent ci, SInt32 flags, VdigIntProc userInterruptProc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputColorSpaceMode(VideoDigitizerComponent ci, SInt16 colorSpaceMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputColorSpaceMode(VideoDigitizerComponent ci, SInt16 *colorSpaceMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetClipState(VideoDigitizerComponent ci, SInt16 clipEnable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetClipState(VideoDigitizerComponent ci, SInt16 *clipEnable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetClipRgn(VideoDigitizerComponent ci, RgnHandle clipRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDClearClipRgn(VideoDigitizerComponent ci, RgnHandle clipRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCLUTInUse(VideoDigitizerComponent ci, CTabHandle *colorTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPLLFilterType(VideoDigitizerComponent ci, SInt16 pllType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPLLFilterType(VideoDigitizerComponent ci, SInt16 *pllType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaskandValue(VideoDigitizerComponent ci, UInt16 blendLevel, SInt32 *mask, SInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetMasterBlendLevel(VideoDigitizerComponent ci, UInt16 *blendLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruDestination(VideoDigitizerComponent ci, PixMapHandle dest, Rect *destRect, MatrixRecord *m, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruOnOff(VideoDigitizerComponent ci, SInt16 state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetFieldPreference(VideoDigitizerComponent ci, SInt16 fieldFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetFieldPreference(VideoDigitizerComponent ci, SInt16 *fieldFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDPreflightDestination(VideoDigitizerComponent ci, Rect *digitizerRect, PixMap **dest, Rect *destRect, MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDPreflightGlobalRect(VideoDigitizerComponent ci, GrafPtr theWindow, Rect *globalRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruGlobalRect(VideoDigitizerComponent ci, GrafPtr theWindow, Rect *globalRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputGammaRecord(VideoDigitizerComponent ci, VDGamRecPtr inputGammaPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputGammaRecord(VideoDigitizerComponent ci, VDGamRecPtr *inputGammaPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetBlackLevelValue(VideoDigitizerComponent ci, UInt16 *blackLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetBlackLevelValue(VideoDigitizerComponent ci, UInt16 *blackLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetWhiteLevelValue(VideoDigitizerComponent ci, UInt16 *whiteLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetWhiteLevelValue(VideoDigitizerComponent ci, UInt16 *whiteLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetVideoDefaults(VideoDigitizerComponent ci, UInt16 *blackLevel, UInt16 *whiteLevel, UInt16 *brightness, UInt16 *hue, UInt16 *saturation, UInt16 *contrast, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetNumberOfInputs(VideoDigitizerComponent ci, SInt16 *inputs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputFormat(VideoDigitizerComponent ci, SInt16 input, SInt16 *format) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInput(VideoDigitizerComponent ci, SInt16 input) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInput(VideoDigitizerComponent ci, SInt16 *input) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputStandard(VideoDigitizerComponent ci, SInt16 inputStandard) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetupBuffers(VideoDigitizerComponent ci, VdigBufferRecListHandle bufferList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGrabOneFrameAsync(VideoDigitizerComponent ci, SInt16 buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDDone(VideoDigitizerComponent ci, SInt16 buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetCompression(VideoDigitizerComponent ci, OSType compressType, SInt16 depth, Rect *bounds, CodecQ spatialQuality, CodecQ temporalQuality, SInt32 keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDCompressOneFrameAsync(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDCompressDone(VideoDigitizerComponent ci, Boolean *done, Ptr *theData, SInt32 *dataSize, UInt8 *similarity, TimeRecord *t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDReleaseCompressBuffer(VideoDigitizerComponent ci, Ptr bufferAddr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetImageDescription(VideoDigitizerComponent ci, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDResetCompressSequence(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetCompressionOnOff(VideoDigitizerComponent ci, Boolean state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCompressionTypes(VideoDigitizerComponent ci, VDCompressionListHandle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetTimeBase(VideoDigitizerComponent ci, TimeBase t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetFrameRate(VideoDigitizerComponent ci, Fixed framesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDataRate(VideoDigitizerComponent ci, SInt32 *milliSecPerFrame, Fixed *framesPerSecond, SInt32 *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSoundInputDriver(VideoDigitizerComponent ci, UInt8 *soundDriverName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDMADepths(VideoDigitizerComponent ci, SInt32 *depthArray, SInt32 *preferredDepth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPreferredTimeScale(VideoDigitizerComponent ci, TimeScale *preferred) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDReleaseAsyncBuffers(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kSelectVDGetMaxSrcRect = 1,
    kSelectVDGetActiveSrcRect = 2,
    kSelectVDSetDigitizerRect = 3,
    kSelectVDGetDigitizerRect = 4,
    kSelectVDGetVBlankRect = 5,
    kSelectVDGetMaskPixMap = 6,
    kSelectVDGetPlayThruDestination = 8,
    kSelectVDUseThisCLUT = 9,
    kSelectVDSetInputGammaValue = 10,
    kSelectVDGetInputGammaValue = 11,
    kSelectVDSetBrightness = 12,
    kSelectVDGetBrightness = 13,
    kSelectVDSetContrast = 14,
    kSelectVDSetHue = 15,
    kSelectVDSetSharpness = 16,
    kSelectVDSetSaturation = 17,
    kSelectVDGetContrast = 18,
    kSelectVDGetHue = 19,
    kSelectVDGetSharpness = 20,
    kSelectVDGetSaturation = 21,
    kSelectVDGrabOneFrame = 22,
    kSelectVDGetMaxAuxBuffer = 23,
    kSelectVDGetDigitizerInfo = 25,
    kSelectVDGetCurrentFlags = 26,
    kSelectVDSetKeyColor = 27,
    kSelectVDGetKeyColor = 28,
    kSelectVDAddKeyColor = 29,
    kSelectVDGetNextKeyColor = 30,
    kSelectVDSetKeyColorRange = 31,
    kSelectVDGetKeyColorRange = 32,
    kSelectVDSetDigitizerUserInterrupt = 33,
    kSelectVDSetInputColorSpaceMode = 34,
    kSelectVDGetInputColorSpaceMode = 35,
    kSelectVDSetClipState = 36,
    kSelectVDGetClipState = 37,
    kSelectVDSetClipRgn = 38,
    kSelectVDClearClipRgn = 39,
    kSelectVDGetCLUTInUse = 40,
    kSelectVDSetPLLFilterType = 41,
    kSelectVDGetPLLFilterType = 42,
    kSelectVDGetMaskandValue = 43,
    kSelectVDSetMasterBlendLevel = 44,
    kSelectVDSetPlayThruDestination = 45,
    kSelectVDSetPlayThruOnOff = 46,
    kSelectVDSetFieldPreference = 47,
    kSelectVDGetFieldPreference = 48,
    kSelectVDPreflightDestination = 50,
    kSelectVDPreflightGlobalRect = 51,
    kSelectVDSetPlayThruGlobalRect = 52,
    kSelectVDSetInputGammaRecord = 53,
    kSelectVDGetInputGammaRecord = 54,
    kSelectVDSetBlackLevelValue = 55,
    kSelectVDGetBlackLevelValue = 56,
    kSelectVDSetWhiteLevelValue = 57,
    kSelectVDGetWhiteLevelValue = 58,
    kSelectVDGetVideoDefaults = 59,
    kSelectVDGetNumberOfInputs = 60,
    kSelectVDGetInputFormat = 61,
    kSelectVDSetInput = 62,
    kSelectVDGetInput = 63,
    kSelectVDSetInputStandard = 64,
    kSelectVDSetupBuffers = 65,
    kSelectVDGrabOneFrameAsync = 66,
    kSelectVDDone = 67,
    kSelectVDSetCompression = 68,
    kSelectVDCompressOneFrameAsync = 69,
    kSelectVDCompressDone = 70,
    kSelectVDReleaseCompressBuffer = 71,
    kSelectVDGetImageDescription = 72,
    kSelectVDResetCompressSequence = 73,
    kSelectVDSetCompressionOnOff = 74,
    kSelectVDGetCompressionTypes = 75,
    kSelectVDSetTimeBase = 76,
    kSelectVDSetFrameRate = 77,
    kSelectVDGetDataRate = 78,
    kSelectVDGetSoundInputDriver = 79,
    kSelectVDGetDMADepths = 80,
    kSelectVDGetPreferredTimeScale = 81,
    kSelectVDReleaseAsyncBuffers = 82,
};

typedef Boolean (*SCModalFilterProcPtr)(DialogPtr, EventRecord*, SInt16*, SInt32);
typedef SCModalFilterProcPtr SCModalFilterUPP;
extern SCModalFilterUPP NewSCModalFilterUPP(SCModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSCModalFilterUPP(SCModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSCModalFilterUPP(DialogPtr, EventRecord*, SInt16*, SInt32, SCModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 (*SCModalHookProcPtr)(DialogPtr, SInt16, void*, SInt32);
typedef SCModalHookProcPtr SCModalHookUPP;
extern SCModalHookUPP NewSCModalHookUPP(SCModalHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSCModalHookUPP(SCModalHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt16 InvokeSCModalHookUPP(DialogPtr, SInt16, void*, SInt32, SCModalHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SCSpatialSettings {
    CodecType codecType;
    CodecComponent codec;
    SInt16 depth;
    CodecQ spatialQuality;
};

struct SCTemporalSettings {
    CodecQ temporalQuality;
    Fixed frameRate;
    SInt32 keyFrameRate;
};

struct SCDataRateSettings {
    SInt32 dataRate;
    SInt32 frameDuration;
    CodecQ minSpatialQuality;
    CodecQ minTemporalQuality;
};

struct SCExtendedProcs {
    SCModalFilterProcPtr filterProc;
    SCModalHookProcPtr hookProc;
    SInt32 refcon;
    Str31 customName;
};

extern ComponentResult SCPositionRect(ComponentInstance ci, Rect *rp, Point *where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCPositionDialog(ComponentInstance ci, SInt16 id, Point *where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePictHandle(ComponentInstance ci, PicHandle testPict, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePictFile(ComponentInstance ci, SInt16 testFileRef, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePixMap(ComponentInstance ci, PixMapHandle testPixMap, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetBestDeviceRect(ComponentInstance ci, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCRequestImageSettings(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressImage(ComponentInstance ci, PixMapHandle src, Rect *srcRect, ImageDescriptionHandle *desc, Handle *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressPicture(ComponentInstance ci, PicHandle srcPicture, PicHandle dstPicture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressPictureFile(ComponentInstance ci, SInt16 srcRefNum, SInt16 dstRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCRequestSequenceSettings(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceBegin(ComponentInstance ci, PixMapHandle src, Rect *srcRect, ImageDescriptionHandle *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceFrame(ComponentInstance ci, PixMapHandle src, Rect *srcRect, Handle *data, SInt32 *dataSize, SInt16 *notSyncFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceEnd(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPictHandleSettings(ComponentInstance ci, PicHandle srcPicture, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPictFileSettings(ComponentInstance ci, SInt16 srcRef, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPixMapSettings(ComponentInstance ci, PixMapHandle src, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetInfo(ComponentInstance ci, OSType type, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetInfo(ComponentInstance ci, OSType type, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCNewGWorld(ComponentInstance ci, GWorldPtr *gwp, Rect *rp, GWorldFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SCParams {
    SInt32 flags;
    CodecType theCodecType;
    CodecComponent theCodec;
    CodecQ spatialQuality;
    CodecQ temporalQuality;
    SInt16 depth;
    Fixed frameRate;
    SInt32 keyFrameRate;
    SInt32 reserved1;
    SInt32 reserved2;
};

typedef ComponentInstance MovieImportComponent;

typedef ComponentInstance MovieExportComponent;

enum {
    canMovieImportHandles = 1,
    canMovieImportFiles = 2,
    hasMovieImportUserInterface = 4,
    canMovieExportHandles = 8,
    canMovieExportFiles = 16,
    hasMovieExportUserInterface = 32,
    dontAutoFileMovieImport = 64,
};

enum {
    kMovieImportHandleSelect = 1,
    kMovieImportFileSelect = 2,
    kMovieImportSetSampleDescriptionSelect = 4,
    kMovieImportSetMediaFileSelect = 5,
    kMovieImportSetDimensionsSelect = 6,
    kMovieImportSetChunkSizeSelect = 7,
    kMovieImportSetProgressProcSelect = 8,
    kMovieImportSetAuxiliaryDataSelect = 9,
    kMovieImportSetFromScrapSelect = 10,
    kMovieImportDoUserDialogSelect = 11,
    kMovieImportSetDurationSelect = 12,
    kMovieExportToHandleSelect = 128,
    kMovieExportToFileSelect = 129,
    kMovieExportDoUserDialogSelect = 130,
    kMovieExportGetAuxiliaryDataSelect = 131,
    kMovieExportSetProgressProcSelect = 132,
};

enum {
    movieImportCreateTrack = 1,
    movieImportInParallel = 2,
    movieImportMustUseTrack = 4,
};

enum {
    movieImportResultUsedMultipleTracks = 8,
};

extern ComponentResult MovieImportHandle(MovieImportComponent ci, Handle dataH, Movie theMovie, Track targetTrack, Track *usedTrack, TimeValue atTime, TimeValue *addedDuration, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportFile(MovieImportComponent ci, const FSSpec *theFile, Movie theMovie, Track targetTrack, Track *usedTrack, TimeValue atTime, TimeValue *addedDuration, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetSampleDuration(MovieImportComponent ci, TimeValue duration, TimeScale scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetSampleDescription(MovieImportComponent ci, SampleDescriptionHandle desc, OSType mediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetMediaFile(MovieImportComponent ci, AliasHandle alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetDimensions(MovieImportComponent ci, Fixed width, Fixed height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetChunkSize(MovieImportComponent ci, SInt32 chunkSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetProgressProc(MovieImportComponent ci, MovieProgressProcPtr proc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetAuxiliaryData(MovieImportComponent ci, Handle data, OSType handleType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetFromScrap(MovieImportComponent ci, Boolean fromScrap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportDoUserDialog(MovieImportComponent ci, const FSSpec *theFile, Handle theData, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetDuration(MovieImportComponent ci, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportToHandle(MovieExportComponent ci, Handle dataH, Movie theMovie, Track onlyThisTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportToFile(MovieExportComponent ci, const FSSpec *theFile, Movie theMovie, Track onlyThisTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportDoUserDialog(MovieExportComponent ci, const FSSpec *theFile, Handle theData, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetAuxiliaryData(MovieExportComponent ci, Handle dataH, OSType *handleType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportSetProgressProc(MovieExportComponent ci, MovieProgressProcPtr proc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance pnotComponent;

enum {
    pnotComponentWantsEvents = 1,
    pnotComponentNeedsNoCache = 2,
};

enum {
    kPreviewShowDataSelector = 1,
    kPreviewMakePreviewSelector = 2,
    kPreviewMakePreviewReferenceSelector = 3,
    kPreviewEventSelector = 4,
};

extern ComponentResult PreviewShowData(pnotComponent p, OSType dataType, Handle data, const Rect *inHere) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewMakePreview(pnotComponent p, OSType *previewType, Handle *previewResult, const FSSpec *sourceFile, ProgressProcRecordPtr progress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewMakePreviewReference(pnotComponent p, OSType *previewType, SInt16 *resID, const FSSpec *sourceFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewEvent(pnotComponent p, EventRecord *e, Boolean *handledEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKTIMECOMPONENTS__ */
