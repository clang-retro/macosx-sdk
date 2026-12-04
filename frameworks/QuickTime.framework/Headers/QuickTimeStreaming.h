/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/QuickTimeStreaming*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __QUICKTIMESTREAMING__
#define __QUICKTIMESTREAMING__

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

typedef struct SHServerEditParameters SHServerEditParameters;
typedef struct SHChunkRecord SHChunkRecord;
typedef struct RTPPayloadCharacteristic RTPPayloadCharacteristic;
typedef struct RTPPayloadSortRequest RTPPayloadSortRequest;
typedef struct SHExtendedChunkRecord SHExtendedChunkRecord;
typedef struct MediaPacketizerRequirements MediaPacketizerRequirements;

enum {
    kQTSStreamMediaType = 'strm',
    kQTSSourcerType = 'srcr',
    kRTPMediaPacketizerType = 'rtpm',
    kRTPPacketBuilderType = 'rtpb',
    kRTPReassemblerType = 'rtpr',
};

typedef struct QTSPresentationRecord *QTSPresentation;

typedef struct QTSStreamRecord *QTSStream;

#define kQTSInvalidPresentation ((QTSPresentation)0L)

#define kQTSInvalidStream ((QTSStream)0L)

typedef ComponentInstance QTSSourcer;

typedef ComponentInstance RTPMediaPacketizer;

typedef ComponentInstance RTPPacketBuilder;

typedef ComponentInstance RTPReassembler;

typedef struct OpaqueRTPPacketGroupHandle *RTPPacketGroupRef;

typedef struct OpaqueRTPPacketHandle *RTPPacketRef;

typedef struct OpaqueRTPPacketRepeatedDataHandle *RTPPacketRepeatedDataRef;

typedef struct QTSStreamBuffer QTSStreamBuffer;

typedef struct QTSMediaParams QTSMediaParams;

typedef struct QTSPresParams QTSPresParams;

typedef struct QTSNewPresentationParams QTSNewPresentationParams;

typedef struct QTSPresIdleParams QTSPresIdleParams;

typedef struct QTSExportParams QTSExportParams;

typedef struct QTSSourcerInitParams QTSSourcerInitParams;

typedef struct RTPMPSampleDataParams RTPMPSampleDataParams;

typedef struct RTPRssmInitParams RTPRssmInitParams;

typedef struct RTPRssmPacket RTPRssmPacket;

typedef struct RTPSendStreamBufferRangeParams RTPSendStreamBufferRangeParams;

struct SHServerEditParameters {
    UInt32 version;
    Fixed editRate;
    TimeValue64 dataStartTime_mediaAxis;
    TimeValue64 dataEndTime_mediaAxis;
};

struct SHChunkRecord {
    UInt32 version;
    long reserved1;
    SInt32 flags;
    UInt32 dataSize;
    UInt8 *dataPtr;
    long reserved2;
    long reserved3;
    TimeValue64 presentationTime;
    long reserved4;
    long reserved5;
    const SHServerEditParameters *serverEditParameters;
    long reserved6;
    long reserved7;
};

typedef ComponentResult (*QTSNotificationProcPtr)(ComponentResult inErr, OSType inNotificationType, void *inNotificationParams, void *inRefCon);
typedef QTSNotificationProcPtr QTSNotificationUPP;
extern QTSNotificationUPP NewQTSNotificationUPP(QTSNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTSNotificationUPP(QTSNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeQTSNotificationUPP(ComponentResult inErr, OSType inNotificationType, void *inNotificationParams, void *inRefCon, QTSNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*QTSModalFilterProcPtr)(DialogPtr inDialog, const EventRecord *inEvent, SInt16 *ioItemHit, void *inRefCon);
typedef QTSModalFilterProcPtr QTSModalFilterUPP;
extern QTSModalFilterUPP NewQTSModalFilterUPP(QTSModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTSModalFilterUPP(QTSModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeQTSModalFilterUPP(DialogPtr inDialog, const EventRecord *inEvent, SInt16 *ioItemHit, void *inRefCon, QTSModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*RTPMPDataReleaseProcPtr)(UInt8 *inData, void *inRefCon);
typedef RTPMPDataReleaseProcPtr RTPMPDataReleaseUPP;
extern RTPMPDataReleaseUPP NewRTPMPDataReleaseUPP(RTPMPDataReleaseProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeRTPMPDataReleaseUPP(RTPMPDataReleaseUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeRTPMPDataReleaseUPP(UInt8 *inData, void *inRefCon, RTPMPDataReleaseUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*RTPPBCallbackProcPtr)(OSType inSelector, void *ioParams, void *inRefCon);
typedef RTPPBCallbackProcPtr RTPPBCallbackUPP;
extern RTPPBCallbackUPP NewRTPPBCallbackUPP(RTPPBCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeRTPPBCallbackUPP(RTPPBCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeRTPPBCallbackUPP(OSType inSelector, void *ioParams, void *inRefCon, RTPPBCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSNewPresentation(const QTSNewPresentationParams *inParams, QTSPresentation *outPresentation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSNewPresentationFromData(OSType inDataType, const void *inData, const SInt64 *inDataLength, const QTSPresParams *inPresParams, QTSPresentation *outPresentation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSNewPresentationFromFile(const FSSpec *inFileSpec, const QTSPresParams *inPresParams, QTSPresentation *outPresentation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSNewPresentationFromDataRef(Handle inDataRef, OSType inDataRefType, const QTSPresParams *inPresParams, QTSPresentation *outPresentation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSDisposePresentation(QTSPresentation inPresentation, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresExport(QTSPresentation inPresentation, QTSStream inStream, QTSExportParams *inExportParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTSPresIdle(QTSPresentation inPresentation, QTSPresIdleParams *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetFlags(QTSPresentation inPresentation, SInt32 inFlags, SInt32 inFlagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetFlags(QTSPresentation inPresentation, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetTimeBase(QTSPresentation inPresentation, TimeBase *outTimeBase) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetTimeScale(QTSPresentation inPresentation, TimeScale *outTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetInfo(QTSPresentation inPresentation, QTSStream inStream, OSType inSelector, void *ioParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetInfo(QTSPresentation inPresentation, QTSStream inStream, OSType inSelector, void *ioParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresHasCharacteristic(QTSPresentation inPresentation, QTSStream inStream, OSType inCharacteristic, Boolean *outHasIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetNotificationProc(QTSPresentation inPresentation, QTSNotificationUPP inNotificationProc, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetNotificationProc(QTSPresentation inPresentation, QTSNotificationUPP *outNotificationProc, void **outRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresPreroll(QTSPresentation inPresentation, QTSStream inStream, UInt32 inTimeValue, Fixed inRate, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresPreroll64(QTSPresentation inPresentation, QTSStream inStream, const TimeValue64 *inPrerollTime, Fixed inRate, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresStart(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSkipTo(QTSPresentation inPresentation, UInt32 inTimeValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSkipTo64(QTSPresentation inPresentation, const TimeValue64 *inTimeValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresStop(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresNewStream(QTSPresentation inPresentation, OSType inDataType, const void *inData, UInt32 inDataLength, SInt32 inFlags, QTSStream *outStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSDisposeStream(QTSStream inStream, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTSPresGetNumStreams(QTSPresentation inPresentation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTSStream QTSPresGetIndStream(QTSPresentation inPresentation, UInt32 inIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTSPresentation QTSGetStreamPresentation(QTSStream inStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetPreferredRate(QTSPresentation inPresentation, Fixed inRate, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetPreferredRate(QTSPresentation inPresentation, Fixed *outRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetEnable(QTSPresentation inPresentation, QTSStream inStream, Boolean inEnableMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetEnable(QTSPresentation inPresentation, QTSStream inStream, Boolean *outEnableMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetPresenting(QTSPresentation inPresentation, QTSStream inStream, Boolean inPresentingMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetPresenting(QTSPresentation inPresentation, QTSStream inStream, Boolean *outPresentingMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetPlayHints(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags, SInt32 inFlagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetPlayHints(QTSPresentation inPresentation, QTSStream inStream, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetGWorld(QTSPresentation inPresentation, QTSStream inStream, CGrafPtr inGWorld, GDHandle inGDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetGWorld(QTSPresentation inPresentation, QTSStream inStream, CGrafPtr *outGWorld, GDHandle *outGDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetClip(QTSPresentation inPresentation, QTSStream inStream, RgnHandle inClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetClip(QTSPresentation inPresentation, QTSStream inStream, RgnHandle *outClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetMatrix(QTSPresentation inPresentation, QTSStream inStream, const MatrixRecord *inMatrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetMatrix(QTSPresentation inPresentation, QTSStream inStream, MatrixRecord *outMatrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetDimensions(QTSPresentation inPresentation, QTSStream inStream, Fixed inWidth, Fixed inHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetDimensions(QTSPresentation inPresentation, QTSStream inStream, Fixed *outWidth, Fixed *outHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetGraphicsMode(QTSPresentation inPresentation, QTSStream inStream, short inMode, const RGBColor *inOpColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetGraphicsMode(QTSPresentation inPresentation, QTSStream inStream, short *outMode, RGBColor *outOpColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetPicture(QTSPresentation inPresentation, QTSStream inStream, PicHandle *outPicture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetVolumes(QTSPresentation inPresentation, QTSStream inStream, short inLeftVolume, short inRightVolume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetVolumes(QTSPresentation inPresentation, QTSStream inStream, short *outLeftVolume, short *outRightVolume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetSettings(QTSPresentation inPresentation, QTSStream inStream, QTAtomContainer *outSettings, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetSettings(QTSPresentation inPresentation, QTSStream inStream, QTAtomSpecPtr inSettings, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSettingsDialog(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags, QTSModalFilterUPP inFilterProc, void *inFilterProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresAddSourcer(QTSPresentation inPresentation, QTSStream inStream, ComponentInstance inSourcer, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresRemoveSourcer(QTSPresentation inPresentation, QTSStream inStream, ComponentInstance inSourcer, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTSPresGetNumSourcers(QTSPresentation inPresentation, QTSStream inStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetIndSourcer(QTSPresentation inPresentation, QTSStream inStream, UInt32 inIndex, ComponentInstance *outSourcer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSNewSourcer(void *params, const QTAtomContainer inSourcerSettings, SInt32 inFlags, ComponentInstance *outSourcer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresGetActiveSegment(QTSPresentation inPresentation, QTSStream inStream, TimeValue64 *outStartTime, TimeValue64 *outDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetActiveSegment(QTSPresentation inPresentation, QTSStream inStream, const TimeValue64 *inStartTime, const TimeValue64 *inDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresInvalidateRegion(QTSPresentation inPresentation, RgnHandle inRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresPreview(QTSPresentation inPresentation, QTSStream inStream, const TimeValue64 *inTimeValue, Fixed inRate, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPresSetVisualContext(QTSPresentation inPresentation, QTSStream inStream, QTVisualContextRef inVisualContext) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

extern OSErr QTSPresGetVisualContext(QTSPresentation inPresentation, QTSStream inStream, QTVisualContextRef *outVisualContext) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

extern OSErr QTSNewStreamBuffer(UInt32 inDataSize, SInt32 inFlags, QTSStreamBuffer **outStreamBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTSFreeMessage(QTSStreamBuffer *inMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSDupMessage(QTSStreamBuffer *inMessage, SInt32 inFlags, QTSStreamBuffer **outDuplicatedMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSCopyMessage(QTSStreamBuffer *inMessage, SInt32 inFlags, QTSStreamBuffer **outCopiedMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFlattenMessage(QTSStreamBuffer *inMessage, SInt32 inFlags, QTSStreamBuffer **outFlattenedMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 QTSMessageLength(QTSStreamBuffer *inMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSStreamBufferDataInfo(QTSStreamBuffer *inStreamBuffer, unsigned char **outDataStart, UInt32 *outDataMaxLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle QTSNewHandle(UInt32 inByteCount, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr QTSNewPtr(UInt32 inByteCount, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTSInitializeMediaParams(QTSMediaParams *inMediaParams) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr QTSGetErrorString(SInt32 inErrorCode, UInt32 inMaxErrorStringLength, char *outErrorString, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSGetOrMakeStatAtomForStream(QTAtomContainer inContainer, QTSStream inStream, QTAtom *outParentAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFindMediaPacketizerForTrack(Track inTrack, long inSampleDescIndex, SInt32 inFlags, QTAtomContainer *outPacketizerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFindMediaPacketizerForPayloadID(long payloadID, SInt32 inFlags, QTAtomContainer *outPacketizerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFindMediaPacketizerForPayloadName(const char *payloadName, SInt32 inFlags, QTAtomContainer *outPacketizerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InitializeQTS(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TerminateQTS(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueQTSMemPtr *QTSMemPtr;

extern QTSMemPtr QTSAllocMemPtr(UInt32 inByteCount, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTSReleaseMemPtr(QTSMemPtr inMemPtr, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTSStreamBuffer * QTSAllocBuffer(SInt32 inSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSDuplicateMessage(QTSStreamBuffer *inMessage, SInt32 inFlags, QTSStreamBuffer **outDuplicatedMessage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSSetNetworkAppName(const char *inAppName, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSGetNetworkAppName(SInt32 inFlags, char **outCStringPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSMediaSetInfo(MediaHandler mh, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSMediaGetInfo(MediaHandler mh, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSMediaSetIndStreamInfo(MediaHandler mh, SInt32 inIndex, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSMediaGetIndStreamInfo(MediaHandler mh, SInt32 inIndex, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerInitialize(QTSSourcer inSourcer, const QTSSourcerInitParams *inInitParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerIdle(QTSSourcer inSourcer, const TimeValue64 *inTime, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerSetEnable(QTSSourcer inSourcer, Boolean inEnableMode, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerGetEnable(QTSSourcer inSourcer, Boolean *outEnableMode, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerSetTimeScale(QTSSourcer inSourcer, TimeScale inTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerGetTimeScale(QTSSourcer inSourcer, TimeScale *outTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerSetInfo(QTSSourcer inSourcer, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTSSourcerGetInfo(QTSSourcer inSourcer, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPInitialize(RTPMediaPacketizer rtpm, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPPreflightMedia(RTPMediaPacketizer rtpm, OSType inMediaType, SampleDescriptionHandle inSampleDescription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPIdle(RTPMediaPacketizer rtpm, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetSampleData(RTPMediaPacketizer rtpm, const RTPMPSampleDataParams *inSampleData, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPFlush(RTPMediaPacketizer rtpm, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPReset(RTPMediaPacketizer rtpm, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetInfo(RTPMediaPacketizer rtpm, OSType inSelector, const void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetInfo(RTPMediaPacketizer rtpm, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetTimeScale(RTPMediaPacketizer rtpm, TimeScale inNewTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetTimeScale(RTPMediaPacketizer rtpm, TimeScale *outTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetTimeBase(RTPMediaPacketizer rtpm, TimeBase inTimeBase) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetTimeBase(RTPMediaPacketizer rtpm, TimeBase *outTimeBase) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPHasCharacteristic(RTPMediaPacketizer rtpm, OSType inSelector, Boolean *outHasIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetPacketBuilder(RTPMediaPacketizer rtpm, ComponentInstance inPacketBuilder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetPacketBuilder(RTPMediaPacketizer rtpm, ComponentInstance *outPacketBuilder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetMediaType(RTPMediaPacketizer rtpm, OSType inMediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetMediaType(RTPMediaPacketizer rtpm, OSType *outMediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetMaxPacketSize(RTPMediaPacketizer rtpm, UInt32 inMaxPacketSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetMaxPacketSize(RTPMediaPacketizer rtpm, UInt32 *outMaxPacketSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetMaxPacketDuration(RTPMediaPacketizer rtpm, UInt32 inMaxPacketDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetMaxPacketDuration(RTPMediaPacketizer rtpm, UInt32 *outMaxPacketDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPDoUserDialog(RTPMediaPacketizer rtpm, ModalFilterUPP inFilterUPP, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetSettingsFromAtomContainerAtAtom(RTPMediaPacketizer rtpm, QTAtomContainer inContainer, QTAtom inParentAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetSettingsIntoAtomContainerAtAtom(RTPMediaPacketizer rtpm, QTAtomContainer inOutContainer, QTAtom inParentAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPGetSettings(RTPMediaPacketizer rtpm, QTAtomContainer *outSettings, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPMPSetSettings(RTPMediaPacketizer rtpm, QTAtomSpecPtr inSettings, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBBeginPacketGroup(RTPPacketBuilder rtpb, SInt32 inFlags, UInt32 inTimeStamp, RTPPacketGroupRef *outPacketGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBEndPacketGroup(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBBeginPacket(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, UInt32 inPacketMaxDataLength, RTPPacketRef *outPacket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBEndPacket(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, UInt32 inTransmissionTimeOffset, UInt32 inDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBAddPacketLiteralData(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, UInt8 *inData, UInt32 inDataLength, RTPPacketRepeatedDataRef *outDataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBAddPacketSampleData(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, RTPMPSampleDataParams *inSampleDataParams, UInt32 inSampleOffset, UInt32 inSampleDataLength, RTPPacketRepeatedDataRef *outDataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBAddPacketSampleData64(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, RTPMPSampleDataParams *inSampleDataParams, const UInt64 *inSampleOffset, UInt32 inSampleDataLength, RTPPacketRepeatedDataRef *outDataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBAddPacketRepeatedData(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, RTPPacketRepeatedDataRef inDataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBReleaseRepeatedData(RTPPacketBuilder rtpb, RTPPacketRepeatedDataRef inDataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBSetPacketSequenceNumber(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, UInt32 inSequenceNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBGetPacketSequenceNumber(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, UInt32 *outSequenceNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBSetPacketTimeStampOffset(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, SInt32 inTimeStampOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBGetPacketTimeStampOffset(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, SInt32 *outTimeStampOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBAddRepeatPacket(RTPPacketBuilder rtpb, SInt32 inFlags, RTPPacketGroupRef inPacketGroup, RTPPacketRef inPacket, TimeValue inTransmissionOffset, UInt32 inSequenceNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBSetCallback(RTPPacketBuilder rtpb, RTPPBCallbackUPP inCallback, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBGetCallback(RTPPacketBuilder rtpb, RTPPBCallbackUPP *outCallback, void **outRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBSetInfo(RTPPacketBuilder rtpb, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBGetInfo(RTPPacketBuilder rtpb, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPPBGetSampleData(RTPPacketBuilder rtpb, RTPMPSampleDataParams *inParams, UInt32 inStartOffset, UInt8 *outDataBuffer, UInt32 inBytesToRead, UInt32 *outBytesRead, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmInitialize(RTPReassembler rtpr, RTPRssmInitParams *inInitParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmHandleNewPacket(RTPReassembler rtpr, QTSStreamBuffer *inStreamBuffer, SInt32 inNumWraparounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmComputeChunkSize(RTPReassembler rtpr, RTPRssmPacket *inPacketListHead, SInt32 inFlags, UInt32 *outChunkDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmAdjustPacketParams(RTPReassembler rtpr, RTPRssmPacket *inPacket, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmCopyDataToChunk(RTPReassembler rtpr, RTPRssmPacket *inPacketListHead, UInt32 inMaxChunkDataSize, SHChunkRecord *inChunk, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSendPacketList(RTPReassembler rtpr, RTPRssmPacket *inPacketListHead, const TimeValue64 *inLastChunkPresentationTime, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetTimeScaleFromPacket(RTPReassembler rtpr, QTSStreamBuffer *inStreamBuffer, TimeScale *outTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetInfo(RTPReassembler rtpr, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetInfo(RTPReassembler rtpr, OSType inSelector, void *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmHasCharacteristic(RTPReassembler rtpr, OSType inCharacteristic, Boolean *outHasIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmReset(RTPReassembler rtpr, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetCapabilities(RTPReassembler rtpr, SInt32 inFlags, SInt32 inFlagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetCapabilities(RTPReassembler rtpr, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetPayloadHeaderLength(RTPReassembler rtpr, UInt32 inPayloadHeaderLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetPayloadHeaderLength(RTPReassembler rtpr, UInt32 *outPayloadHeaderLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetTimeScale(RTPReassembler rtpr, TimeScale inSHTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetTimeScale(RTPReassembler rtpr, TimeScale *outSHTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmNewStreamHandler(RTPReassembler rtpr, OSType inSHType, SampleDescriptionHandle inSampleDescription, TimeScale inSHTimeScale, ComponentInstance *outHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetStreamHandler(RTPReassembler rtpr, ComponentInstance inStreamHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetStreamHandler(RTPReassembler rtpr, ComponentInstance *outStreamHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSendStreamHandlerChanged(RTPReassembler rtpr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSetSampleDescription(RTPReassembler rtpr, SampleDescriptionHandle inSampleDescription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetChunkAndIncrRefCount(RTPReassembler rtpr, UInt32 inChunkDataSize, const TimeValue64 *inChunkPresentationTime, SHChunkRecord **outChunk) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSendChunkAndDecrRefCount(RTPReassembler rtpr, SHChunkRecord *inChunk, const SHServerEditParameters *inServerEdit, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSendLostChunk(RTPReassembler rtpr, const TimeValue64 *inChunkPresentationTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmSendStreamBufferRange(RTPReassembler rtpr, RTPSendStreamBufferRangeParams *inParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmClearCachedPackets(RTPReassembler rtpr, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmFillPacketListParams(RTPReassembler rtpr, RTPRssmPacket *inPacketListHead, SInt32 inNumWraparounds, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmReleasePacketList(RTPReassembler rtpr, RTPRssmPacket *inPacketListHead) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmIncrChunkRefCount(RTPReassembler rtpr, SHChunkRecord *inChunk) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmDecrChunkRefCount(RTPReassembler rtpr, SHChunkRecord *inChunk) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct QTSPanelFilterParams QTSPanelFilterParams;

typedef Boolean (*QTSPanelFilterProcPtr)(QTSPanelFilterParams *inParams, void *inRefCon);
typedef QTSPanelFilterProcPtr QTSPanelFilterUPP;
extern QTSPanelFilterUPP NewQTSPanelFilterUPP(QTSPanelFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void DisposeQTSPanelFilterUPP(QTSPanelFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern Boolean InvokeQTSPanelFilterUPP(QTSPanelFilterParams *inParams, void *inRefCon, QTSPanelFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr QTSPresSettingsDialogWithFilters(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags, QTSModalFilterUPP inFilterProc, void *inFilterProcRefCon, QTSPanelFilterUPP inPanelFilterProc, void *inPanelFilterProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr QTSPresGetSettingsAsText(QTSPresentation inPresentation, QTSStream inStream, SInt32 inFlags, OSType inSettingsType, Handle *outText, QTSPanelFilterUPP inPanelFilterProc, void *inPanelFilterProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult RTPMPGetSettingsAsText(RTPMediaPacketizer rtpm, Handle *text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct QTSStatHelperRecord *QTSStatHelper;

typedef struct QTSStatHelperNextParams QTSStatHelperNextParams;

extern OSErr QTSNewStatHelper(QTSPresentation inPresentation, QTSStream inStream, OSType inStatType, SInt32 inFlags, QTSStatHelper *outStatHelper) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSDisposeStatHelper(QTSStatHelper inStatHelper) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSStatHelperGetStats(QTSStatHelper inStatHelper) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSStatHelperResetIter(QTSStatHelper inStatHelper) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTSStatHelperNext(QTSStatHelper inStatHelper, QTSStatHelperNextParams *ioParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTSStatHelperGetNumStats(QTSStatHelper inStatHelper) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSInsertStatistic(QTAtomContainer inContainer, QTAtom inParentAtom, OSType inStatType, void *inStatData, UInt32 inStatDataLength, OSType inStatDataFormat, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSInsertStatisticName(QTAtomContainer inContainer, QTAtom inParentAtom, OSType inStatType, const char *inStatName, UInt32 inStatNameLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSInsertStatisticUnits(QTAtomContainer inContainer, QTAtom inParentAtom, OSType inStatType, OSType inUnitsType, const char *inUnitsName, UInt32 inUnitsNameLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct QTSTransportPref QTSTransportPref;

typedef struct QTSProxyPref QTSProxyPref;

typedef struct QTSNoProxyPref QTSNoProxyPref;

typedef struct QTSInstantOnPref QTSInstantOnPref;

extern OSErr QTSPrefsAddProxySetting(OSType proxyType, SInt32 portNum, UInt32 flags, ConstStr255Param serverNameStr, ConstStr255Param userNameStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsFindProxyByType(OSType proxyType, UInt32 flags, UInt32 flagsMask, QTSProxyPref **proxyHndl, SInt16 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsAddConnectionSetting(OSType protocol, SInt32 portID, UInt32 flags, UInt32 seed, Fixed weight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsFindConnectionByType(OSType protocol, UInt32 flags, UInt32 flagsMask, QTSTransportPref **connectionHndl, SInt16 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsGetActiveConnection(OSType protocol, QTSTransportPref *connectInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsGetNoProxyURLs(QTSNoProxyPref **noProxyHndl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsSetNoProxyURLs(char *urls, UInt32 flags, UInt32 seed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSPrefsAddProxyUserInfo(OSType proxyType, SInt32 flags, SInt32 flagsMask, StringPtr username, StringPtr password) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr QTSPrefsFindProxyUserInfoByType(OSType proxyType, SInt32 flags, SInt32 flagsMask, StringPtr username, StringPtr password) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr QTSPrefsGetInstantOnSettings(QTSInstantOnPref *outPref, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTSPrefsSetInstantOnSettings(QTSInstantOnPref *inPref, SInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

struct RTPPayloadCharacteristic {
    OSType tag;
    long value;
};

struct RTPPayloadSortRequest {
    long characteristicCount;
    RTPPayloadCharacteristic characteristic[1];
};

typedef RTPPayloadSortRequest *RTPPayloadSortRequestPtr;

struct SHExtendedChunkRecord {
    SHChunkRecord chunk;
    SInt32 extendedFlags;
    SInt32 extendedData[10];
};

struct MediaPacketizerRequirements {
    OSType mediaType;
    OSType dataFormat;
    UInt32 capabilityFlags;
    UInt8 canPackMatrixType;
    UInt8 reserved1;
    UInt8 reserved2;
    UInt8 reserved3;
};

typedef MediaPacketizerRequirements *MediaPacketizerRequirementsPtr;

extern OSErr QTSFindReassemblerForPayloadID(UInt8 inPayloadID, RTPPayloadSortRequest *inSortInfo, QTAtomContainer *outReassemblerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFindReassemblerForPayloadName(const char *inPayloadName, RTPPayloadSortRequest *inSortInfo, QTAtomContainer *outReassemblerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTSFindMediaPacketizer(MediaPacketizerRequirementsPtr inPacketizerinfo, SampleDescriptionHandle inSampleDescription, RTPPayloadSortRequestPtr inSortInfo, QTAtomContainer *outPacketizerList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult RTPRssmGetExtChunkAndIncrRefCount(RTPReassembler rtpr, UInt32 inChunkDataSize, const TimeValue64 *inChunkPresentationTime, SInt32 inFlags, SHExtendedChunkRecord **outChunk) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKTIMESTREAMING__ */
