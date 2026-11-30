/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/ImageCodec*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __IMAGECODEC__
#define __IMAGECODEC__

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

typedef struct CodecCapabilities CodecCapabilities;
typedef struct CodecCompressParams CodecCompressParams;
typedef struct CodecDecompressParams CodecDecompressParams;

typedef ComponentInstance ImageTranscoderComponent;

extern OSStatus ICMCompressorSessionDropFrame(ICMCompressorSessionRef session, ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressorSessionEmitEncodedFrame(ICMCompressorSessionRef session, ICMMutableEncodedFrameRef encodedFrame, long numberOfSourceFrames, ICMCompressorSourceFrameRef sourceFrames[]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMCompressorSourceFrameGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMCompressorSourceFrameRef ICMCompressorSourceFrameRetain(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMCompressorSourceFrameRelease(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CVPixelBufferRef ICMCompressorSourceFrameGetPixelBuffer(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern long ICMCompressorSourceFrameGetDisplayNumber(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressorSourceFrameGetDisplayTimeStampAndDuration(ICMCompressorSourceFrameRef sourceFrame, TimeValue64 *displayTimeStampOut, TimeValue64 *displayDurationOut, TimeScale *timeScaleOut, ICMValidTimeFlags *validTimeFlagsOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMCompressionFrameOptionsRef ICMCompressorSourceFrameGetFrameOptions(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressorSourceFrameDetachPixelBuffer(ICMCompressorSourceFrameRef sourceFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageTranscoderBeginSequence(ImageTranscoderComponent itc, ImageDescriptionHandle srcDesc, ImageDescriptionHandle *dstDesc, void *data, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageTranscoderConvert(ImageTranscoderComponent itc, void *srcData, long srcDataSize, void **dstData, long *dstDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageTranscoderDisposeData(ImageTranscoderComponent itc, void *dstData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageTranscoderEndSequence(ImageTranscoderComponent itc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct ImageSubCodecDecompressCapabilities ImageSubCodecDecompressCapabilities;

typedef struct ImageSubCodecDecompressRecord ImageSubCodecDecompressRecord;

typedef struct EffectSource EffectSource;

typedef EffectSource *EffectSourcePtr;

typedef struct EffectsFrameParams EffectsFrameParams;

typedef EffectsFrameParams *EffectsFrameParamsPtr;

typedef struct CDSequenceDataSource CDSequenceDataSource;

typedef CDSequenceDataSource *CDSequenceDataSourcePtr;

typedef long QTParameterValidationOptions;

typedef unsigned long SMPTEWipeType;

typedef unsigned long SMPTEFlags;

typedef long SMPTEFrameReference;

typedef void (*ImageCodecTimeTriggerProcPtr)(void *refcon);
typedef ImageCodecTimeTriggerProcPtr ImageCodecTimeTriggerUPP;
extern ImageCodecTimeTriggerUPP NewImageCodecTimeTriggerUPP(ImageCodecTimeTriggerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeImageCodecTimeTriggerUPP(ImageCodecTimeTriggerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeImageCodecTimeTriggerUPP(void *refcon, ImageCodecTimeTriggerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ImageCodecDrawBandCompleteProcPtr)(void *refcon, ComponentResult drawBandResult, UInt32 drawBandCompleteFlags);
typedef ImageCodecDrawBandCompleteProcPtr ImageCodecDrawBandCompleteUPP;
extern ImageCodecDrawBandCompleteUPP NewImageCodecDrawBandCompleteUPP(ImageCodecDrawBandCompleteProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeImageCodecDrawBandCompleteUPP(ImageCodecDrawBandCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeImageCodecDrawBandCompleteUPP(void *refcon, ComponentResult drawBandResult, UInt32 drawBandCompleteFlags, ImageCodecDrawBandCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*ImageCodecMPDrawBandProcPtr)(void *refcon, ImageSubCodecDecompressRecord *drp);
typedef ImageCodecMPDrawBandProcPtr ImageCodecMPDrawBandUPP;
extern ImageCodecMPDrawBandUPP NewImageCodecMPDrawBandUPP(ImageCodecMPDrawBandProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeImageCodecMPDrawBandUPP(ImageCodecMPDrawBandUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeImageCodecMPDrawBandUPP(void *refcon, ImageSubCodecDecompressRecord *drp, ImageCodecMPDrawBandUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetCodecInfo(ComponentInstance ci, CodecInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetCompressionTime(ComponentInstance ci, PixMapHandle src, const Rect *srcRect, short depth, CodecQ *spatialQuality, CodecQ *temporalQuality, unsigned long *time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetMaxCompressionSize(ComponentInstance ci, PixMapHandle src, const Rect *srcRect, short depth, CodecQ quality, long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecPreCompress(ComponentInstance ci, CodecCompressParams *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecBandCompress(ComponentInstance ci, CodecCompressParams *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecPreDecompress(ComponentInstance ci, CodecDecompressParams *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecBandDecompress(ComponentInstance ci, CodecDecompressParams *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecBusy(ComponentInstance ci, ImageSequence seq) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetCompressedImageSize(ComponentInstance ci, ImageDescriptionHandle desc, Ptr data, long bufferSize, ICMDataProcRecordPtr dataProc, long *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetSimilarity(ComponentInstance ci, PixMapHandle src, const Rect *srcRect, ImageDescriptionHandle desc, Ptr data, Fixed *similarity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecTrimImage(ComponentInstance ci, ImageDescriptionHandle Desc, Ptr inData, long inBufferSize, ICMDataProcRecordPtr dataProc, Ptr outData, long outBufferSize, ICMFlushProcRecordPtr flushProc, Rect *trimRect, ICMProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecRequestSettings(ComponentInstance ci, Handle settings, Rect *rp, ModalFilterUPP filterProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetSettings(ComponentInstance ci, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecSetSettings(ComponentInstance ci, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecFlush(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecSetTimeCode(ComponentInstance ci, void *timeCodeFormat, void *timeCodeTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecIsImageDescriptionEquivalent(ComponentInstance ci, ImageDescriptionHandle newDesc, Boolean *equivalent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecNewMemory(ComponentInstance ci, Ptr *data, Size dataSize, long dataUse, ICMMemoryDisposedUPP memoryGoneProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDisposeMemory(ComponentInstance ci, Ptr data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecHitTestData(ComponentInstance ci, ImageDescriptionHandle desc, void *data, Size dataSize, Point where, Boolean *hit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecNewImageBufferMemory(ComponentInstance ci, CodecDecompressParams *params, long flags, ICMMemoryDisposedUPP memoryGoneProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecExtractAndCombineFields(ComponentInstance ci, long fieldFlags, void *data1, long dataSize1, ImageDescriptionHandle desc1, void *data2, long dataSize2, ImageDescriptionHandle desc2, void *outputData, long *outDataSize, ImageDescriptionHandle descOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetMaxCompressionSizeWithSources(ComponentInstance ci, PixMapHandle src, const Rect *srcRect, short depth, CodecQ quality, CDSequenceDataSourcePtr sourceData, long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecSetTimeBase(ComponentInstance ci, void *base) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecSourceChanged(ComponentInstance ci, UInt32 majorSourceChangeSeed, UInt32 minorSourceChangeSeed, CDSequenceDataSourcePtr sourceData, long *flagsOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecFlushFrame(ComponentInstance ci, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetSettingsAsText(ComponentInstance ci, Handle *text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetParameterListHandle(ComponentInstance ci, Handle *parameterDescriptionHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetParameterList(ComponentInstance ci, QTAtomContainer *parameterDescription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecCreateStandardParameterDialog(ComponentInstance ci, QTAtomContainer parameterDescription, QTAtomContainer parameters, QTParameterDialogOptions dialogOptions, DialogPtr existingDialog, short existingUserItem, QTParameterDialog *createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecIsStandardParameterDialogEvent(ComponentInstance ci, EventRecord *pEvent, QTParameterDialog createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDismissStandardParameterDialog(ComponentInstance ci, QTParameterDialog createdDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecStandardParameterDialogDoAction(ComponentInstance ci, QTParameterDialog createdDialog, long action, void *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecNewImageGWorld(ComponentInstance ci, CodecDecompressParams *params, GWorldPtr *newGW, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDisposeImageGWorld(ComponentInstance ci, GWorldPtr theGW) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecHitTestDataWithFlags(ComponentInstance ci, ImageDescriptionHandle desc, void *data, Size dataSize, Point where, long *hit, long hitFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecValidateParameters(ComponentInstance ci, QTAtomContainer parameters, QTParameterValidationOptions validationFlags, StringPtr errorString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetBaseMPWorkFunction(ComponentInstance ci, ComponentMPWorkFunctionUPP *workFunction, void **refCon, ImageCodecMPDrawBandUPP drawProc, void *drawProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecLockBits(ComponentInstance ci, CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecUnlockBits(ComponentInstance ci, CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecRequestGammaLevel(ComponentInstance ci, Fixed srcGammaLevel, Fixed dstGammaLevel, long *codecCanMatch) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetSourceDataGammaLevel(ComponentInstance ci, Fixed *sourceDataGammaLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecGetDecompressLatency(ComponentInstance ci, TimeRecord *latency) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecMergeFloatingImageOntoWindow(ComponentInstance ci, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecRemoveFloatingImage(ComponentInstance ci, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecGetDITLForSize(ComponentInstance ci, Handle *ditl, Point *requestedSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecDITLInstall(ComponentInstance ci, DialogRef d, short itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecDITLEvent(ComponentInstance ci, DialogRef d, short itemOffset, const EventRecord *theEvent, short *itemHit, Boolean *handled) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecDITLItem(ComponentInstance ci, DialogRef d, short itemOffset, short itemNum) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecDITLRemove(ComponentInstance ci, DialogRef d, short itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecDITLValidateInput(ComponentInstance ci, Boolean *ok) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult ImageCodecGetPreferredChunkSizeAndAlignment(ComponentInstance ci, ImageDescriptionHandle desc, Fixed frameRate, UInt32 dataRate, long *bytesPerChunk, long *alignment) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecPrepareToCompressFrames(ComponentInstance ci, ICMCompressorSessionRef session, ICMCompressionSessionOptionsRef compressionSessionOptions, ImageDescriptionHandle imageDescription, void *reserved, CFDictionaryRef *compressorPixelBufferAttributesOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecEncodeFrame(ComponentInstance ci, ICMCompressorSourceFrameRef sourceFrame, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecCompleteFrame(ComponentInstance ci, ICMCompressorSourceFrameRef sourceFrame, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecBeginPass(ComponentInstance ci, ICMCompressionPassModeFlags passModeFlags, UInt32 flags, ICMMultiPassStorageRef multiPassStorage) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecEndPass(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecProcessBetweenPasses(ComponentInstance ci, ICMMultiPassStorageRef multiPassStorage, Boolean *interpassProcessingDoneOut, ICMCompressionPassModeFlags *requestedNextPassModeFlagsOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult ImageCodecPreflight(ComponentInstance ci, CodecDecompressParams *params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecInitialize(ComponentInstance ci, ImageSubCodecDecompressCapabilities *cap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecBeginBand(ComponentInstance ci, CodecDecompressParams *params, ImageSubCodecDecompressRecord *drp, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDrawBand(ComponentInstance ci, ImageSubCodecDecompressRecord *drp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEndBand(ComponentInstance ci, ImageSubCodecDecompressRecord *drp, OSErr result, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecQueueStarting(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecQueueStopping(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDroppingFrame(ComponentInstance ci, const ImageSubCodecDecompressRecord *drp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecScheduleFrame(ComponentInstance ci, const ImageSubCodecDecompressRecord *drp, ImageCodecTimeTriggerUPP triggerProc, void *triggerProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecCancelTrigger(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecDecodeBand(ComponentInstance ci, ImageSubCodecDecompressRecord *drp, unsigned long flags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult ImageCodecEffectSetup(ComponentInstance effect, EffectsFrameParamsPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectBegin(ComponentInstance effect, CodecDecompressParams *decompressParams, EffectsFrameParamsPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectRenderFrame(ComponentInstance effect, EffectsFrameParamsPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectConvertEffectSourceToFormat(ComponentInstance effect, EffectSourcePtr sourceToConvert, ImageDescriptionHandle requestedDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectCancel(ComponentInstance effect, EffectsFrameParamsPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectGetSpeed(ComponentInstance effect, QTAtomContainer parameters, Fixed *pFPS) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectPrepareSMPTEFrame(ComponentInstance effect, PixMapPtr destPixMap, SMPTEFrameReference *returnValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectDisposeSMPTEFrame(ComponentInstance effect, SMPTEFrameReference frameRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ImageCodecEffectRenderSMPTEFrame(ComponentInstance effect, PixMapPtr destPixMap, SMPTEFrameReference frameRef, Fixed effectPercentageEven, Fixed effectPercentageOdd, Rect *pSourceRect, MatrixRecord *matrixP, SMPTEWipeType effectNumber, long xRepeat, long yRepeat, SMPTEFlags flags, Fixed penWidth, long strokeValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct CodecCapabilities {
    SInt32 flags;
    SInt16 wantedPixelSize;
    SInt16 extendWidth;
    SInt16 extendHeight;
    SInt16 bandMin;
    SInt16 bandInc;
    SInt16 pad;
    UInt32 time;
};

struct CodecCompressParams {
    ImageSequence sequenceID;
    ImageDescriptionHandle imageDescription;
    Ptr data;
    SInt32 bufferSize;
    SInt32 frameNumber;
    SInt32 startLine;
    SInt32 stopLine;
    SInt32 conditionFlags;
    CodecFlags callerFlags;
    CodecCapabilities *capabilities;
    ProgressProcRecord progressProcRecord;
    CompletionProcRecord completionProcRecord;
    FlushProcRecord flushProcRecord;
    PixMap srcPixMap;
    PixMap prevPixMap;
    CodecQ spatialQuality;
    CodecQ temporalQuality;
    Fixed similarity;
    DataRateParamsPtr dataRateParams;
    SInt32 reserved;
};

struct CodecDecompressParams {
    ImageSequence sequenceID;
    ImageDescriptionHandle imageDescription;
    Ptr data;
    SInt32 bufferSize;
    SInt32 frameNumber;
    SInt32 startLine;
    SInt32 stopLine;
    SInt32 conditionFlags;
    CodecFlags callerFlags;
    CodecCapabilities *capabilities;
    ProgressProcRecord progressProcRecord;
    CompletionProcRecord completionProcRecord;
    DataProcRecord dataProcRecord;
    CGrafPtr port;
    PixMap dstPixMap;
    BitMapPtr maskBits;
    PixMapPtr mattePixMap;
    Rect srcRect;
    MatrixRecord *matrix;
    CodecQ accuracy;
    SInt16 transferMode;
    SInt32 reserved[2];
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __IMAGECODEC__ */
