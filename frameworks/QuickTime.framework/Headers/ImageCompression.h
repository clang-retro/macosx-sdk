/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/ImageCompression*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __IMAGECOMPRESSION__
#define __IMAGECOMPRESSION__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<QuartzCore/CoreVideo.h>)
#include <QuartzCore/CoreVideo.h>
#else
#include <OpenGL/OpenGL.h>
typedef struct __CVBuffer *CVBufferRef;
typedef CVBufferRef CVImageBufferRef;
typedef CVImageBufferRef CVPixelBufferRef;
typedef struct __CVPixelBufferPool *CVPixelBufferPoolRef;
typedef struct CVTimeStamp CVTimeStamp;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ICMEncodedFrameOutputRecord ICMEncodedFrameOutputRecord;
typedef struct ICMSourceTrackingCallbackRecord ICMSourceTrackingCallbackRecord;
typedef struct ICMDecompressionTrackingCallbackRecord ICMDecompressionTrackingCallbackRecord;
typedef struct ICMMultiPassStorageCallbacks ICMMultiPassStorageCallbacks;
typedef struct ICMFrameTimeRecord ICMFrameTimeRecord;
typedef struct ICMPixelFormatInfo ICMPixelFormatInfo;
typedef struct MovieRecord MovieRecord;
typedef struct MatrixRecord MatrixRecord;
typedef struct ProgressProcRecord ProgressProcRecord;
typedef struct CompletionProcRecord CompletionProcRecord;
typedef struct DataProcRecord DataProcRecord;
typedef struct FlushProcRecord FlushProcRecord;
typedef struct AlignmentProcRecord AlignmentProcRecord;
typedef struct DataRateParams DataRateParams;
typedef struct ImageDescription ImageDescription;
typedef struct CodecInfo CodecInfo;
typedef struct CodecNameSpec CodecNameSpec;
typedef struct CodecNameSpecList CodecNameSpecList;

enum {
    kRawCodecType = 'raw ',
    kCinepakCodecType = 'cvid',
    kGraphicsCodecType = 'smc ',
    kAnimationCodecType = 'rle ',
    kVideoCodecType = 'rpza',
    kComponentVideoCodecType = 'yuv2',
    kJPEGCodecType = 'jpeg',
    kMotionJPEGACodecType = 'mjpa',
    kMotionJPEGBCodecType = 'mjpb',
    kSGICodecType = '.SGI',
    kPlanarRGBCodecType = '8BPS',
    kMacPaintCodecType = 'PNTG',
    kGIFCodecType = 'gif ',
    kPhotoCDCodecType = 'kpcd',
    kQuickDrawGXCodecType = 'qdgx',
    kAVRJPEGCodecType = 'avr ',
    kOpenDMLJPEGCodecType = 'dmb1',
    kBMPCodecType = 'WRLE',
    kWindowsRawCodecType = 'WRAW',
    kVectorCodecType = 'path',
    kQuickDrawCodecType = 'qdrw',
    kWaterRippleCodecType = 'ripl',
    kFireCodecType = 'fire',
    kCloudCodecType = 'clou',
    kH261CodecType = 'h261',
    kH263CodecType = 'h263',
    kDVCNTSCCodecType = 'dvc ',
    kDVCPALCodecType = 'dvcp',
    kDVCProPALCodecType = 'dvpp',
    kDVCPro50NTSCCodecType = 'dv5n',
    kDVCPro50PALCodecType = 'dv5p',
    kBaseCodecType = 'base',
    kFLCCodecType = 'flic',
    kTargaCodecType = 'tga ',
    kPNGCodecType = 'png ',
    kTIFFCodecType = 'tiff',
    kComponentVideoSigned = 'yuvu',
    kComponentVideoUnsigned = 'yuvs',
    kCMYKCodecType = 'cmyk',
    kMicrosoftVideo1CodecType = 'msvc',
    kSorensonCodecType = 'SVQ1',
    kSorenson3CodecType = 'SVQ3',
    kIndeo4CodecType = 'IV41',
    kMPEG4VisualCodecType = 'mp4v',
    k64ARGBCodecType = 'b64a',
    k48RGBCodecType = 'b48r',
    k32AlphaGrayCodecType = 'b32a',
    k16GrayCodecType = 'b16g',
    kMpegYUV420CodecType = 'myuv',
    kYUV420CodecType = 'y420',
    kSorensonYUV9CodecType = 'syv9',
    k422YpCbCr8CodecType = '2vuy',
    k444YpCbCr8CodecType = 'v308',
    k4444YpCbCrA8CodecType = 'v408',
    k422YpCbCr16CodecType = 'v216',
    k422YpCbCr10CodecType = 'v210',
    k444YpCbCr10CodecType = 'v410',
    k4444YpCbCrA8RCodecType = 'r408',
    kJPEG2000CodecType = 'mjp2',
    kPixletCodecType = 'pxlt',
    kH264CodecType = 'avc1',
};

typedef Component CodecComponent;

#define anyCodec ((CodecComponent)0)

#define bestSpeedCodec ((CodecComponent)-1)

#define bestFidelityCodec ((CodecComponent)-2)

#define bestCompressionCodec ((CodecComponent)-3)

typedef OSType ComponentPropertyClass;

typedef OSType ComponentPropertyID;

typedef OSType ComponentValueType;

typedef void *ComponentValuePtr;

typedef const void *ConstComponentValuePtr;

typedef struct OpaqueQTComponentPropertyListenerCollection *QTComponentPropertyListenersRef;

typedef void (*QTComponentPropertyListenerProcPtr)(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, void *inUserData);
typedef QTComponentPropertyListenerProcPtr QTComponentPropertyListenerUPP;
extern QTComponentPropertyListenerUPP NewQTComponentPropertyListenerUPP(QTComponentPropertyListenerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTComponentPropertyListenerUPP(QTComponentPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void InvokeQTComponentPropertyListenerUPP(ComponentInstance inComponent, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, void *inUserData, QTComponentPropertyListenerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef Boolean (*QTComponentPropertyListenerFilterProcPtr)(QTComponentPropertyListenersRef inCollection, const void *inFilterProcRefCon, ComponentInstance inNotifier, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inListenerCallbackProc, const void *inListenerProcRefCon);
typedef QTComponentPropertyListenerFilterProcPtr QTComponentPropertyListenerFilterUPP;
extern QTComponentPropertyListenerFilterUPP NewQTComponentPropertyListenerFilterUPP(QTComponentPropertyListenerFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void DisposeQTComponentPropertyListenerFilterUPP(QTComponentPropertyListenerFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean InvokeQTComponentPropertyListenerFilterUPP(QTComponentPropertyListenersRef inCollection, const void *inFilterProcRefCon, ComponentInstance inNotifier, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, QTComponentPropertyListenerUPP inListenerCallbackProc, const void *inListenerProcRefCon, QTComponentPropertyListenerFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef SInt64 TimeValue64;

typedef UInt32 MediaSampleFlags;

typedef struct OpaqueQTVisualContext *QTVisualContextRef;

typedef struct OpaqueICMCompressionSession *ICMCompressionSessionRef;

typedef struct OpaqueICMCompressionSessionOptions *ICMCompressionSessionOptionsRef;

typedef struct OpaqueICMCompressionFrameOptions *ICMCompressionFrameOptionsRef;

typedef const struct OpaqueICMEncodedFrame *ICMEncodedFrameRef;

typedef struct OpaqueICMEncodedFrame *ICMMutableEncodedFrameRef;

typedef struct OpaqueICMDecompressionSession *ICMDecompressionSessionRef;

typedef struct OpaqueICMDecompressionSessionOptions *ICMDecompressionSessionOptionsRef;

typedef struct OpaqueICMDecompressionFrameOptions *ICMDecompressionFrameOptionsRef;

typedef struct OpaqueICMMultiPassStorage *ICMMultiPassStorageRef;

typedef struct OpaqueICMCompressorSession *ICMCompressorSessionRef;

typedef struct OpaqueICMCompressorSourceFrame *ICMCompressorSourceFrameRef;

typedef UInt16 ICMFrameType;

typedef UInt32 ICMValidTimeFlags;

typedef UInt32 ICMCompressionPassModeFlags;

typedef UInt32 ICMDecompressionTrackingFlags;

typedef UInt32 ICMSourceTrackingFlags;

typedef UInt32 ICMMultiPassStorageStep;

typedef UInt32 ICMMultiPassStorageCreationFlags;

typedef long ImageSequenceDataSource;

typedef long ImageTranscodeSequence;

typedef long ImageFieldSequence;

enum {
    kICMFrameType_I = 'I',
    kICMFrameType_P = 'P',
    kICMFrameType_B = 'B',
    kICMFrameType_Unknown = 0,
};

enum {
    kICMValidTime_DisplayTimeStampIsValid = 1 << 0,
    kICMValidTime_DisplayDurationIsValid = 1 << 1,
    kICMValidTime_DecodeTimeStampIsValid = 1 << 2,
    kICMValidTime_DecodeDurationIsValid = 1 << 3,
    kICMValidTime_DisplayOffsetIsValid = 1 << 4,
};

enum {
    kICMCompressionPassMode_OutputEncodedFrames = 1 << 0,
    kICMCompressionPassMode_WriteToMultiPassStorage = 1 << 1,
    kICMCompressionPassMode_ReadFromMultiPassStorage = 1 << 2,
};

enum {
    kICMDecompressionTracking_LastCall = 1 << 0,
    kICMDecompressionTracking_ReleaseSourceData = 1 << 1,
    kICMDecompressionTracking_EmittingFrame = 1 << 2,
    kICMDecompressionTracking_FrameDecoded = 1 << 3,
    kICMDecompressionTracking_FrameDropped = 1 << 4,
    kICMDecompressionTracking_FrameNeedsRequeueing = 1 << 5,
};

enum {
    kICMSourceTracking_LastCall = 1 << 0,
    kICMSourceTracking_ReleasedPixelBuffer = 1 << 1,
    kICMSourceTracking_FrameWasEncoded = 1 << 2,
    kICMSourceTracking_FrameWasDropped = 1 << 3,
    kICMSourceTracking_FrameWasMerged = 1 << 4,
    kICMSourceTracking_FrameTimeWasChanged = 1 << 5,
    kICMSourceTracking_CopiedPixelBuffer = 1 << 6,
};

enum {
    kICMMultiPassStorage_GetFirstTimeStamp = 1,
    kICMMultiPassStorage_GetPreviousTimeStamp = 2,
    kICMMultiPassStorage_GetNextTimeStamp = 3,
    kICMMultiPassStorage_GetFirstTimeStampAfter = 4,
    kICMMultiPassStorage_GetLastTimeStampBefore = 5,
};

enum {
    kICMMultiPassStorage_DoNotDeleteWhenDone = 1 << 0,
};

typedef OSStatus (*ICMEncodedFrameOutputCallback)(void *encodedFrameOutputRefCon, ICMCompressionSessionRef session, OSStatus err, ICMEncodedFrameRef encodedFrame, void *reserved);

typedef void (*ICMSourceTrackingCallback)(void *sourceTrackingRefCon, ICMSourceTrackingFlags sourceTrackingFlags, void *sourceFrameRefCon, void *reserved);

typedef void (*ICMDecompressionTrackingCallback)(void *decompressionTrackingRefCon, OSStatus result, ICMDecompressionTrackingFlags decompressionTrackingFlags, CVPixelBufferRef pixelBuffer, TimeValue64 displayTime, TimeValue64 displayDuration, ICMValidTimeFlags validTimeFlags, void *reserved, void *sourceFrameRefCon);

typedef OSStatus (*ICMMultiPassSetDataAtTimeStampCallback)(void *storageRefCon, TimeValue64 timeStamp, long index, CFDataRef data);

typedef OSStatus (*ICMMultiPassGetTimeStampCallback)(void *storageRefCon, TimeValue64 fromTimeStamp, ICMMultiPassStorageStep step, TimeValue64 *timeStampOut);

typedef OSStatus (*ICMMultiPassCopyDataAtTimeStampCallback)(void *storageRefCon, TimeValue64 timeStamp, long index, CFMutableDataRef *dataOut);

typedef void (*ICMMultiPassReleaseCallback)(void *storageRefCon);

struct ICMEncodedFrameOutputRecord {
    ICMEncodedFrameOutputCallback encodedFrameOutputCallback;
    void *encodedFrameOutputRefCon;
    CFAllocatorRef frameDataAllocator;
};

struct ICMSourceTrackingCallbackRecord {
    ICMSourceTrackingCallback sourceTrackingCallback;
    void *sourceTrackingRefCon;
};

struct ICMDecompressionTrackingCallbackRecord {
    ICMDecompressionTrackingCallback decompressionTrackingCallback;
    void *decompressionTrackingRefCon;
};

struct ICMMultiPassStorageCallbacks {
    UInt32 version;
    void *storageRefCon;
    ICMMultiPassSetDataAtTimeStampCallback setDataAtTimeStampCallback;
    ICMMultiPassGetTimeStampCallback getTimeStampCallback;
    ICMMultiPassCopyDataAtTimeStampCallback copyDataAtTimeStampCallback;
    ICMMultiPassReleaseCallback releaseCallback;
};

typedef OSErr (*ICMDataProcPtr)(Ptr *dataP, long bytesNeeded, long refcon);
typedef ICMDataProcPtr ICMDataUPP;
extern ICMDataUPP NewICMDataUPP(ICMDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMDataUPP(ICMDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeICMDataUPP(Ptr *dataP, long bytesNeeded, long refcon, ICMDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*ICMFlushProcPtr)(Ptr data, long bytesAdded, long refcon);
typedef ICMFlushProcPtr ICMFlushUPP;
extern ICMFlushUPP NewICMFlushUPP(ICMFlushProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMFlushUPP(ICMFlushUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeICMFlushUPP(Ptr data, long bytesAdded, long refcon, ICMFlushUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ICMCompletionProcPtr)(OSErr result, short flags, long refcon);
typedef ICMCompletionProcPtr ICMCompletionUPP;
extern ICMCompletionUPP NewICMCompletionUPP(ICMCompletionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMCompletionUPP(ICMCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeICMCompletionUPP(OSErr result, short flags, long refcon, ICMCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*ICMProgressProcPtr)(short message, Fixed completeness, long refcon);
typedef ICMProgressProcPtr ICMProgressUPP;
extern ICMProgressUPP NewICMProgressUPP(ICMProgressProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMProgressUPP(ICMProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeICMProgressUPP(short message, Fixed completeness, long refcon, ICMProgressUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ICMAlignmentProcPtr)(Rect *rp, long refcon);
typedef ICMAlignmentProcPtr ICMAlignmentUPP;
extern ICMAlignmentUPP NewICMAlignmentUPP(ICMAlignmentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMAlignmentUPP(ICMAlignmentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeICMAlignmentUPP(Rect *rp, long refcon, ICMAlignmentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ICMCursorShieldedProcPtr)(const Rect *r, void *refcon, long flags);
typedef ICMCursorShieldedProcPtr ICMCursorShieldedUPP;
extern ICMCursorShieldedUPP NewICMCursorShieldedUPP(ICMCursorShieldedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMCursorShieldedUPP(ICMCursorShieldedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeICMCursorShieldedUPP(const Rect *r, void *refcon, long flags, ICMCursorShieldedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ICMMemoryDisposedProcPtr)(Ptr memoryBlock, void *refcon);
typedef ICMMemoryDisposedProcPtr ICMMemoryDisposedUPP;
extern ICMMemoryDisposedUPP NewICMMemoryDisposedUPP(ICMMemoryDisposedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMMemoryDisposedUPP(ICMMemoryDisposedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeICMMemoryDisposedUPP(Ptr memoryBlock, void *refcon, ICMMemoryDisposedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*ICMConvertDataFormatProcPtr)(void *refCon, long flags, Handle desiredFormat, Handle sourceDataFormat, void *srcData, long srcDataSize, void **dstData, long *dstDataSize);
typedef ICMConvertDataFormatProcPtr ICMConvertDataFormatUPP;
extern ICMConvertDataFormatUPP NewICMConvertDataFormatUPP(ICMConvertDataFormatProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeICMConvertDataFormatUPP(ICMConvertDataFormatUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeICMConvertDataFormatUPP(void *refCon, long flags, Handle desiredFormat, Handle sourceDataFormat, void *srcData, long srcDataSize, void **dstData, long *dstDataSize, ICMConvertDataFormatUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QDPixProcPtr)(PixMap *src, Rect *srcRect, MatrixRecord *matrix, short mode, RgnHandle mask, PixMap *matte, Rect *matteRect, short flags);
typedef QDPixProcPtr QDPixUPP;
extern QDPixUPP NewQDPixUPP(QDPixProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDPixUPP(QDPixUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQDPixUPP(PixMap *src, Rect *srcRect, MatrixRecord *matrix, short mode, RgnHandle mask, PixMap *matte, Rect *matteRect, short flags, QDPixUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DataProcRecord ICMDataProcRecord;

typedef DataProcRecord *ICMDataProcRecordPtr;

typedef FlushProcRecord ICMFlushProcRecord;

typedef FlushProcRecord *ICMFlushProcRecordPtr;

typedef CompletionProcRecord ICMCompletionProcRecord;

typedef CompletionProcRecord *ICMCompletionProcRecordPtr;

typedef ProgressProcRecord ICMProgressProcRecord;

typedef ProgressProcRecord *ICMProgressProcRecordPtr;

typedef AlignmentProcRecord ICMAlignmentProcRecord;

typedef AlignmentProcRecord *ICMAlignmentProcRecordPtr;

struct ICMFrameTimeRecord {
    wide value;
    long scale;
    void *base;
    long duration;
    Fixed rate;
    long recordSize;
    long frameNumber;
    long flags;
    wide virtualStartTime;
    long virtualDuration;
};

typedef ICMFrameTimeRecord *ICMFrameTimePtr;

struct ICMPixelFormatInfo {
    long size;
    unsigned long formatFlags;
    short bitsPerPixel[14];
    Fixed defaultGammaLevel;
    short horizontalSubsampling[14];
    short verticalSubsampling[14];
    long cmpCount;
    long cmpSize;
};

typedef ICMPixelFormatInfo *ICMPixelFormatInfoPtr;

extern CFTypeID ICMCompressionSessionGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMCompressionSessionRef ICMCompressionSessionRetain(ICMCompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMCompressionSessionRelease(ICMCompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef OSType CodecType;

extern OSStatus ICMCompressionSessionCreate(CFAllocatorRef allocator, int width, int height, CodecType cType, TimeScale timescale, ICMCompressionSessionOptionsRef compressionOptions, CFDictionaryRef sourcePixelBufferAttributes, ICMEncodedFrameOutputRecord *encodedFrameOutputRecord, ICMCompressionSessionRef *compressionSessionOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CVPixelBufferPoolRef ICMCompressionSessionGetPixelBufferPool(ICMCompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionEncodeFrame(ICMCompressionSessionRef session, CVPixelBufferRef pixelBuffer, TimeValue64 displayTimeStamp, TimeValue64 displayDuration, ICMValidTimeFlags validTimeFlags, ICMCompressionFrameOptionsRef frameOptions, ICMSourceTrackingCallbackRecord *sourceTrackingCallback, void *sourceFrameRefCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionCompleteFrames(ICMCompressionSessionRef session, Boolean completeAllFrames, TimeValue64 completeUntilDisplayTimeStamp, TimeValue64 nextDisplayTimeStamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionSessionSupportsMultiPassEncoding(ICMCompressionSessionRef session, UInt32 multiPassStyleFlags, ICMCompressionPassModeFlags *firstPassModeFlagsOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionBeginPass(ICMCompressionSessionRef session, ICMCompressionPassModeFlags passModeFlags, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionEndPass(ICMCompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionProcessBetweenPasses(ICMCompressionSessionRef session, UInt32 flags, Boolean *interpassProcessingDoneOut, ICMCompressionPassModeFlags *requestedNextPassModeFlagsOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef ImageDescription **ImageDescriptionHandle;

extern OSStatus ICMCompressionSessionGetImageDescription(ICMCompressionSessionRef session, ImageDescriptionHandle *imageDescOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeScale ICMCompressionSessionGetTimeScale(ICMCompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionGetPropertyInfo(ICMCompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionGetProperty(ICMCompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionSetProperty(ICMCompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMCompressionSessionOptionsGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsCreate(CFAllocatorRef allocator, ICMCompressionSessionOptionsRef *options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsCreateCopy(CFAllocatorRef allocator, ICMCompressionSessionOptionsRef originalOptions, ICMCompressionSessionOptionsRef *copiedOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMCompressionSessionOptionsRef ICMCompressionSessionOptionsRetain(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMCompressionSessionOptionsRelease(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetAllowTemporalCompression(ICMCompressionSessionOptionsRef options, Boolean allowTemporalCompression) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionSessionOptionsGetAllowTemporalCompression(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetAllowFrameReordering(ICMCompressionSessionOptionsRef options, Boolean allowFrameReordering) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionSessionOptionsGetAllowFrameReordering(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetMaxKeyFrameInterval(ICMCompressionSessionOptionsRef options, SInt32 maxKeyFrameInterval) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt32 ICMCompressionSessionOptionsGetMaxKeyFrameInterval(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetAllowFrameTimeChanges(ICMCompressionSessionOptionsRef options, Boolean allowFrameTimeChanges) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionSessionOptionsGetAllowFrameTimeChanges(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetDurationsNeeded(ICMCompressionSessionOptionsRef options, Boolean decodeDurationsNeeded) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionSessionOptionsGetDurationsNeeded(ICMCompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsGetPropertyInfo(ICMCompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsGetProperty(ICMCompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionSessionOptionsSetProperty(ICMCompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMCompressionFrameOptionsGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsCreate(CFAllocatorRef allocator, ICMCompressionSessionRef session, ICMCompressionFrameOptionsRef *options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsCreateCopy(CFAllocatorRef allocator, ICMCompressionFrameOptionsRef originalOptions, ICMCompressionFrameOptionsRef *copiedOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMCompressionFrameOptionsRef ICMCompressionFrameOptionsRetain(ICMCompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMCompressionFrameOptionsRelease(ICMCompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsSetForceKeyFrame(ICMCompressionFrameOptionsRef options, Boolean forceKeyFrame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean ICMCompressionFrameOptionsGetForceKeyFrame(ICMCompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsSetFrameType(ICMCompressionFrameOptionsRef options, ICMFrameType frameType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMFrameType ICMCompressionFrameOptionsGetFrameType(ICMCompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsGetPropertyInfo(ICMCompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsGetProperty(ICMCompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMCompressionFrameOptionsSetProperty(ICMCompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMEncodedFrameGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMEncodedFrameRef ICMEncodedFrameRetain(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMEncodedFrameRelease(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern UInt8 * ICMEncodedFrameGetDataPtr(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ByteCount ICMEncodedFrameGetBufferSize(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ByteCount ICMEncodedFrameGetDataSize(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetDataSize(ICMMutableEncodedFrameRef frame, ByteCount dataSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern UInt32 ICMEncodedFrameGetDecodeNumber(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeScale ICMEncodedFrameGetTimeScale(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameGetImageDescription(ICMEncodedFrameRef frame, ImageDescriptionHandle *imageDescOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMValidTimeFlags ICMEncodedFrameGetValidTimeFlags(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 ICMEncodedFrameGetDecodeTimeStamp(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 ICMEncodedFrameGetDisplayTimeStamp(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 ICMEncodedFrameGetDisplayOffset(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 ICMEncodedFrameGetDecodeDuration(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TimeValue64 ICMEncodedFrameGetDisplayDuration(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetValidTimeFlags(ICMMutableEncodedFrameRef frame, ICMValidTimeFlags validTimeFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetDecodeTimeStamp(ICMMutableEncodedFrameRef frame, TimeValue64 decodeTimeStamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetDisplayTimeStamp(ICMMutableEncodedFrameRef frame, TimeValue64 displayTimeStamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetDecodeDuration(ICMMutableEncodedFrameRef frame, TimeValue64 decodeDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetDisplayDuration(ICMMutableEncodedFrameRef frame, TimeValue64 displayDuration) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern MediaSampleFlags ICMEncodedFrameGetMediaSampleFlags(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetMediaSampleFlags(ICMMutableEncodedFrameRef frame, MediaSampleFlags mediaSampleFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMFrameType ICMEncodedFrameGetFrameType(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetFrameType(ICMMutableEncodedFrameRef frame, ICMFrameType frameType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Float32 ICMEncodedFrameGetSimilarity(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameSetSimilarity(ICMMutableEncodedFrameRef frame, Float32 similarity) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void * ICMEncodedFrameGetSourceFrameRefCon(ICMEncodedFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMEncodedFrameCreateMutable(ICMCompressorSessionRef session, ICMCompressorSourceFrameRef sourceFrame, ByteCount bufferSize, ICMMutableEncodedFrameRef *frameOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMDecompressionSessionGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMDecompressionSessionRef ICMDecompressionSessionRetain(ICMDecompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMDecompressionSessionRelease(ICMDecompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionCreate(CFAllocatorRef allocator, ImageDescriptionHandle desc, ICMDecompressionSessionOptionsRef decompressionOptions, CFDictionaryRef destinationPixelBufferAttributes, ICMDecompressionTrackingCallbackRecord *trackingCallbackRecord, ICMDecompressionSessionRef *decompressionSessionOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionCreateForVisualContext(CFAllocatorRef allocator, ImageDescriptionHandle desc, ICMDecompressionSessionOptionsRef decompressionOptions, QTVisualContextRef visualContext, ICMDecompressionTrackingCallbackRecord *trackingCallbackRecord, ICMDecompressionSessionRef *decompressionSessionOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionDecodeFrame(ICMDecompressionSessionRef session, const UInt8 *data, ByteCount dataSize, ICMDecompressionFrameOptionsRef frameOptions, void *sourceFrameRefCon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionGetPropertyInfo(ICMDecompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionGetProperty(ICMDecompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionSetProperty(ICMDecompressionSessionRef session, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionSetNonScheduledDisplayTime(ICMDecompressionSessionRef session, TimeValue64 nonScheduledDisplayTime, TimeScale nonScheduledDisplayTimeScale, UInt32 unusedFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionSetNonScheduledDisplayDirection(ICMDecompressionSessionRef session, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionFlush(ICMDecompressionSessionRef session) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMDecompressionSessionOptionsGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMDecompressionSessionOptionsRef ICMDecompressionSessionOptionsRetain(ICMDecompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMDecompressionSessionOptionsRelease(ICMDecompressionSessionOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionOptionsCreate(CFAllocatorRef allocator, ICMDecompressionSessionOptionsRef *options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionOptionsCreateCopy(CFAllocatorRef allocator, ICMDecompressionSessionOptionsRef originalOptions, ICMDecompressionSessionOptionsRef *copiedOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionOptionsGetPropertyInfo(ICMDecompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionOptionsGetProperty(ICMDecompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionSessionOptionsSetProperty(ICMDecompressionSessionOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMDecompressionFrameOptionsGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMDecompressionFrameOptionsRef ICMDecompressionFrameOptionsRetain(ICMDecompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMDecompressionFrameOptionsRelease(ICMDecompressionFrameOptionsRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionFrameOptionsCreate(CFAllocatorRef allocator, ICMDecompressionFrameOptionsRef *options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionFrameOptionsCreateCopy(CFAllocatorRef allocator, ICMDecompressionFrameOptionsRef originalOptions, ICMDecompressionFrameOptionsRef *copiedOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionFrameOptionsGetPropertyInfo(ICMDecompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionFrameOptionsGetProperty(ICMDecompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMDecompressionFrameOptionsSetProperty(ICMDecompressionFrameOptionsRef options, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID ICMMultiPassStorageGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ICMMultiPassStorageRef ICMMultiPassStorageRetain(ICMMultiPassStorageRef multiPassStorage) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void ICMMultiPassStorageRelease(ICMMultiPassStorageRef multiPassStorage) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMMultiPassStorageCreateWithTemporaryFile(CFAllocatorRef allocator, FSRef *directoryRef, CFStringRef fileName, ICMMultiPassStorageCreationFlags flags, ICMMultiPassStorageRef *multiPassStorageOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMMultiPassStorageCreateWithCallbacks(CFAllocatorRef allocator, ICMMultiPassStorageCallbacks *callbacks, ICMMultiPassStorageRef *multiPassStorageOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMMultiPassStorageSetDataAtTimeStamp(ICMMultiPassStorageRef multiPassStorage, TimeValue64 timeStamp, long index, CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMMultiPassStorageGetTimeStamp(ICMMultiPassStorageRef multiPassStorage, TimeValue64 fromTimeStamp, ICMMultiPassStorageStep step, TimeValue64 *timeStampOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMMultiPassStorageCopyDataAtTimeStamp(ICMMultiPassStorageRef multiPassStorage, TimeValue64 timeStamp, long index, CFMutableDataRef *dataOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMImageDescriptionGetPropertyInfo(ImageDescriptionHandle inDesc, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ComponentValueType *outPropType, ByteCount *outPropValueSize, UInt32 *outPropertyFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMImageDescriptionGetProperty(ImageDescriptionHandle inDesc, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ComponentValuePtr outPropValueAddress, ByteCount *outPropValueSizeUsed) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ICMImageDescriptionSetProperty(ImageDescriptionHandle inDesc, ComponentPropertyClass inPropClass, ComponentPropertyID inPropID, ByteCount inPropValueSize, ConstComponentValuePtr inPropValueAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt16 CodecFlags;

typedef UInt32 CodecQ;

typedef Component DecompressorComponent;

typedef SInt32 ImageSequence;

typedef MatrixRecord *MatrixRecordPtr;

extern OSErr DecompressSequenceBeginS(ImageSequence *seqID, ImageDescriptionHandle desc, Ptr data, long dataSize, CGrafPtr port, GDHandle gdh, const Rect *srcRect, MatrixRecordPtr matrix, short mode, RgnHandle mask, CodecFlags flags, CodecQ accuracy, DecompressorComponent codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DecompressSequenceFrameS(ImageSequence seqID, Ptr data, long dataSize, CodecFlags inFlags, CodecFlags *outFlags, ICMCompletionProcRecordPtr asyncCompletionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DecompressSequenceFrameWhen(ImageSequence seqID, Ptr data, long dataSize, CodecFlags inFlags, CodecFlags *outFlags, ICMCompletionProcRecordPtr asyncCompletionProc, const ICMFrameTimeRecord *frameTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCSequenceMaxCompressionSize(ImageSequence seqID, PixMapHandle src, long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequencePreferredPacketSize(ImageSequence seqID, long preferredPacketSizeInBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDSequenceMatrix(ImageSequence seqID, MatrixRecordPtr matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceFlags(ImageSequence seqID, long flags, long flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceTimeCode(ImageSequence seqID, void *timeCodeFormat, void *timeCodeTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceNonScheduledDisplayTime(ImageSequence sequence, TimeValue64 displayTime, TimeScale displayTimeScale, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GetDSequenceNonScheduledDisplayTime(ImageSequence sequence, TimeValue64 *displayTime, TimeScale *displayTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr SetDSequenceNonScheduledDisplayDirection(ImageSequence sequence, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr GetDSequenceNonScheduledDisplayDirection(ImageSequence sequence, Fixed *rate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr ReplaceDSequenceImageDescription(ImageSequence seqID, ImageDescriptionHandle newDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PtInDSequenceData(ImageSequence seqID, void *data, Size dataSize, Point where, Boolean *hit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HitTestDSequenceData(ImageSequence seqID, void *data, Size dataSize, Point where, long *hit, long hitFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceEquivalentImageDescription(ImageSequence seqID, ImageDescriptionHandle newDesc, Boolean *equivalent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceEquivalentImageDescriptionS(ImageSequence seqID, ImageDescriptionHandle newDesc, Boolean *equivalent, Boolean *canSwitch) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceNewMemory(ImageSequence seqID, Ptr *data, Size dataSize, long dataUse, ICMMemoryDisposedUPP memoryGoneProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceDisposeMemory(ImageSequence seqID, Ptr data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceNewDataSource(ImageSequence seqID, ImageSequenceDataSource *sourceID, OSType sourceType, long sourceInputNumber, Handle dataDescription, ICMConvertDataFormatUPP transferProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceDisposeDataSource(ImageSequenceDataSource sourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceSetSourceData(ImageSequenceDataSource sourceID, void *data, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceChangedSourceData(ImageSequenceDataSource sourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceSetSourceDataQueue(ImageSequenceDataSource sourceID, QHdrPtr dataQueue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceGetDataSource(ImageSequence seqID, ImageSequenceDataSource *sourceID, OSType sourceType, long sourceInputNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceSetTimeBase(ImageSequence seqID, void *base) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceFlush(ImageSequence seqID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceInvalidate(ImageSequence seqID, RgnHandle invalRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMShieldSequenceCursor(ImageSequence seqID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ICMDecompressComplete(ImageSequence seqID, OSErr err, short flag, ICMCompletionProcRecordPtr completionRtn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMDecompressCompleteS(ImageSequence seqID, OSErr err, short flag, ICMCompletionProcRecordPtr completionRtn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSequenceLockBits(ImageSequence seqID, PixMapPtr dst, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSequenceUnlockBits(ImageSequence seqID, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSequenceGetInfo(ImageSequence seqID, OSType which, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSequenceSetInfo(ImageSequence seqID, OSType which, void *data, Size dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSequenceGetChainMember(ImageSequence seqID, ImageSequence *retSeqID, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMGetPixelFormatInfo(OSType PixelFormat, ICMPixelFormatInfoPtr theInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ICMSetPixelFormatInfo(OSType PixelFormat, ICMPixelFormatInfoPtr theInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageFieldSequenceBegin(ImageFieldSequence *ifs, ImageDescriptionHandle desc1, ImageDescriptionHandle desc2, ImageDescriptionHandle descOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageFieldSequenceExtractCombine(ImageFieldSequence ifs, long fieldFlags, void *data1, long dataSize1, void *data2, long dataSize2, void *outputData, long *outDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageFieldSequenceEnd(ImageFieldSequence ifs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageTranscodeSequenceBegin(ImageTranscodeSequence *its, ImageDescriptionHandle srcDesc, OSType destType, ImageDescriptionHandle *dstDesc, void *data, long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageTranscodeSequenceEnd(ImageTranscodeSequence its) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageTranscodeFrame(ImageTranscodeSequence its, void *srcData, long srcDataSize, void **dstData, long *dstDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ImageTranscodeDisposeFrameData(ImageTranscodeSequence its, void *dstData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddImageDescriptionExtension(ImageDescriptionHandle desc, Handle extension, long idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeImageDescriptionForPixMap(PixMapHandle pixmap, ImageDescriptionHandle *idh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short QTGetPixelSize(OSType PixelFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short QTGetPixelFormatDepthForImageDescription(OSType PixelFormat) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr QTNewGWorld(GWorldPtr *offscreenGWorld, OSType PixelFormat, const Rect *boundsRect, CTabHandle cTable, GDHandle aGDevice, GWorldFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNewGWorldFromPtr(GWorldPtr *gw, OSType pixelFormat, const Rect *boundsRect, CTabHandle cTable, GDHandle aGDevice, GWorldFlags flags, void *baseAddr, long rowBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GWorldFlags QTUpdateGWorld(GWorldPtr *offscreenGWorld, OSType PixelFormat, const Rect *boundsRect, CTabHandle cTable, GDHandle aGDevice, GWorldFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTPhotoSetSampling(ComponentInstance codec, short yH, short yV, short cbH, short cbV, short crH, short crV) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTPhotoSetRestartInterval(ComponentInstance codec, unsigned short restartInterval) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTPhotoDefineHuffmanTable(ComponentInstance codec, short componentNumber, Boolean isDC, unsigned char *lengthCounts, unsigned char *values) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTPhotoDefineQuantizationTable(ComponentInstance codec, short componentNumber, unsigned char *table) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompAdd(wide *src, wide *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompSub(wide *src, wide *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompNeg(wide *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompShift(wide *src, short shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompMul(long src1, long src2, wide *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long CompDiv(wide *numerator, long denominator, long *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompFixMul(wide *compSrc, Fixed fixSrc, wide *compDst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompMulDiv(wide *co, long mul, long divisor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CompMulDivTrunc(wide *co, long mul, long divisor, long *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long CompCompare(const wide *a, const wide *minusb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern unsigned long CompSquareRoot(const wide *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixMulDiv(Fixed src, Fixed mul, Fixed divisor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed UnsignedFixMulDiv(Fixed src, Fixed mul, Fixed divisor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract FracSinCos(Fixed degree, Fract *cosOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixExp2(Fixed src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixLog2(Fixed src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixPow(Fixed base, Fixed exp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GDHasScale(GDHandle gdh, short depth, Fixed *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GDGetScale(GDHandle gdh, Fixed *scale, short *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GDSetScale(GDHandle gdh, Fixed scale, short flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QuadToQuadMatrix(const Fixed *source, const Fixed *dest, MatrixRecord *map) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSequenceProgressProc(ImageSequence seqID, ICMProgressProcRecord *progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct MovieRecord {
    SInt32 data[1];
};
#endif

typedef MovieRecord *Movie;

typedef SInt32 QTAtom;

typedef SInt32 QTAtomType;

typedef SInt32 QTAtomID;

typedef Handle QTAtomContainer;

struct MatrixRecord {
    Fixed matrix[3][3];
};

typedef Component CompressorComponent;

typedef OSErr (*DataProcPtr)(Ptr*, SInt32, SInt32);
typedef DataProcPtr DataUPP;

typedef OSErr (*FlushProcPtr)(Ptr, SInt32, SInt32);
typedef FlushProcPtr FlushUPP;

typedef void (*CompletionProcPtr)(OSErr, SInt16, SInt32);
typedef CompletionProcPtr CompletionUPP;

typedef OSErr (*ProgressProcPtr)(SInt16, Fixed, SInt32);
typedef ProgressProcPtr ProgressUPP;

typedef void (*StdPixProcPtr)(PixMap*, Rect*, MatrixRecord*, SInt16, RgnHandle, PixMap*, Rect*, SInt16);
typedef StdPixProcPtr StdPixUPP;
extern StdPixUPP NewStdPixUPP(StdPixProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeStdPixUPP(StdPixUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeStdPixUPP(PixMap*, Rect*, MatrixRecord*, SInt16, RgnHandle, PixMap*, Rect*, SInt16, StdPixUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ProgressProcRecord {
    ProgressProcPtr progressProc;
    SInt32 progressRefCon;
};

typedef ProgressProcRecord *ProgressProcRecordPtr;

struct CompletionProcRecord {
    CompletionProcPtr completionProc;
    SInt32 completionRefCon;
};

typedef CompletionProcRecord *CompletionProcRecordPtr;

struct DataProcRecord {
    DataProcPtr dataProc;
    SInt32 dataRefCon;
};

typedef DataProcRecord *DataProcRecordPtr;

struct FlushProcRecord {
    FlushProcPtr flushProc;
    SInt32 flushRefCon;
};

typedef FlushProcRecord *FlushProcRecordPtr;

typedef void (*AlignmentProcPtr)(Rect*, SInt32);
typedef AlignmentProcPtr AlignmentUPP;

struct AlignmentProcRecord {
    AlignmentProcPtr alignmentProc;
    SInt32 alignmentRefCon;
};

typedef AlignmentProcRecord *AlignmentProcRecordPtr;

struct DataRateParams {
    SInt32 dataRate;
    SInt32 dataOverrun;
    SInt32 frameDuration;
    SInt32 keyFrameRate;
    CodecQ minSpatialQuality;
    CodecQ minTemporalQuality;
};

typedef DataRateParams *DataRateParamsPtr;

struct ImageDescription {
    SInt32 idSize;
    CodecType cType;
    SInt32 resvd1;
    SInt16 resvd2;
    SInt16 dataRefIndex;
    SInt16 version;
    SInt16 revisionLevel;
    SInt32 vendor;
    CodecQ temporalQuality;
    CodecQ spatialQuality;
    SInt16 width;
    SInt16 height;
    Fixed hRes;
    Fixed vRes;
    SInt32 dataSize;
    SInt16 frameCount;
    char name[32];
    SInt16 depth;
    SInt16 clutID;
};

typedef ImageDescription *ImageDescriptionPtr;

struct CodecInfo {
    char typeName[32];
    SInt16 version;
    SInt16 revisionLevel;
    SInt32 vendor;
    SInt32 decompressFlags;
    SInt32 compressFlags;
    SInt32 formatFlags;
    UInt8 compressionAccuracy;
    UInt8 decompressionAccuracy;
    UInt16 compressionSpeed;
    UInt16 decompressionSpeed;
    UInt8 compressionLevel;
    char resvd;
    SInt16 minimumHeight;
    SInt16 minimumWidth;
    SInt16 decompressPipelineLatency;
    SInt16 compressPipelineLatency;
    SInt32 privateData;
};

struct CodecNameSpec {
    CodecComponent codec;
    CodecType cType;
    char typeName[32];
    Handle name;
};

struct CodecNameSpecList {
    SInt16 count;
    CodecNameSpec list[1];
};

typedef CodecNameSpecList *CodecNameSpecListPtr;

extern OSErr CodecManagerVersion(SInt32 *version) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCodecNameList(CodecNameSpecListPtr *list, SInt16 showAll) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeCodecNameList(CodecNameSpecListPtr list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCodecInfo(CodecInfo *info, CodecType cType, CodecComponent codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMaxCompressionSize(PixMapHandle src, const Rect *srcRect, SInt16 colorDepth, CodecQ quality, CodecType cType, CompressorComponent codec, SInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCompressionTime(PixMapHandle src, const Rect *srcRect, SInt16 colorDepth, CodecType cType, CompressorComponent codec, CodecQ *spatialQuality, CodecQ *temporalQuality, UInt32 *compressTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompressImage(PixMapHandle src, const Rect *srcRect, CodecQ quality, CodecType cType, ImageDescriptionHandle desc, Ptr data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FCompressImage(PixMapHandle src, const Rect *srcRect, SInt16 colorDepth, CodecQ quality, CodecType cType, CompressorComponent codec, CTabHandle clut, CodecFlags flags, SInt32 bufferSize, FlushProcRecordPtr flushProc, ProgressProcRecordPtr progressProc, ImageDescriptionHandle desc, Ptr data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DecompressImage(Ptr data, ImageDescriptionHandle desc, PixMapHandle dst, const Rect *srcRect, const Rect *dstRect, SInt16 mode, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FDecompressImage(Ptr data, ImageDescriptionHandle desc, PixMapHandle dst, const Rect *srcRect, MatrixRecordPtr matrix, SInt16 mode, RgnHandle mask, PixMapHandle matte, const Rect *matteRect, CodecQ accuracy, DecompressorComponent codec, SInt32 bufferSize, DataProcRecordPtr dataProc, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompressSequenceBegin(ImageSequence *seqID, PixMapHandle src, PixMapHandle prev, const Rect *srcRect, const Rect *prevRect, SInt16 colorDepth, CodecType cType, CompressorComponent codec, CodecQ spatialQuality, CodecQ temporalQuality, SInt32 keyFrameRate, CTabHandle clut, CodecFlags flags, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompressSequenceFrame(ImageSequence seqID, PixMapHandle src, const Rect *srcRect, CodecFlags flags, Ptr data, SInt32 *dataSize, UInt8 *similarity, CompletionProcRecordPtr asyncCompletionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DecompressSequenceBegin(ImageSequence *seqID, ImageDescriptionHandle desc, CGrafPtr port, GDHandle gdh, const Rect *srcRect, MatrixRecordPtr matrix, SInt16 mode, RgnHandle mask, CodecFlags flags, CodecQ accuracy, DecompressorComponent codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DecompressSequenceFrame(ImageSequence seqID, Ptr data, CodecFlags inFlags, CodecFlags *outFlags, CompletionProcRecordPtr asyncCompletionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceMatrix(ImageSequence seqID, MatrixRecordPtr matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceMatte(ImageSequence seqID, PixMapHandle matte, const Rect *matteRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceMask(ImageSequence seqID, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceTransferMode(ImageSequence seqID, SInt16 mode, const RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceDataProc(ImageSequence seqID, DataProcRecordPtr dataProc, SInt32 bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceAccuracy(ImageSequence seqID, CodecQ accuracy) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDSequenceSrcRect(ImageSequence seqID, const Rect *srcRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDSequenceImageBuffer(ImageSequence seqID, GWorldPtr *gworld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDSequenceScreenBuffer(ImageSequence seqID, GWorldPtr *gworld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequenceQuality(ImageSequence seqID, CodecQ spatialQuality, CodecQ temporalQuality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequencePrev(ImageSequence seqID, PixMapHandle prev, const Rect *prevRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequenceFlushProc(ImageSequence seqID, FlushProcRecordPtr flushProc, SInt32 bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequenceKeyFrameRate(ImageSequence seqID, SInt32 keyframerate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCSequenceKeyFrameRate(ImageSequence seqID, SInt32 *keyframerate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCSequencePrevBuffer(ImageSequence seqID, GWorldPtr *gworld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceBusy(ImageSequence seqID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CDSequenceEnd(ImageSequence seqID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCompressedImageSize(ImageDescriptionHandle desc, Ptr data, SInt32 bufferSize, DataProcRecordPtr dataProc, SInt32 *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSimilarity(PixMapHandle src, const Rect *srcRect, ImageDescriptionHandle desc, Ptr data, Fixed *similarity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetImageDescriptionCTable(ImageDescriptionHandle desc, CTabHandle *ctable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetImageDescriptionCTable(ImageDescriptionHandle desc, CTabHandle ctable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetImageDescriptionExtension(ImageDescriptionHandle desc, Handle *extension, SInt32 idType, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveImageDescriptionExtension(ImageDescription **desc, SInt32 type, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountImageDescriptionExtensionType(ImageDescription **desc, SInt32 type, SInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetNextImageDescriptionExtensionType(ImageDescription **desc, SInt32 *type) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FindCodec(CodecType cType, CodecComponent specCodec, CompressorComponent *compressor, DecompressorComponent *decompressor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompressPicture(PicHandle srcPicture, PicHandle dstPicture, CodecQ quality, CodecType cType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FCompressPicture(PicHandle srcPicture, PicHandle dstPicture, SInt16 colorDepth, CTabHandle clut, CodecQ quality, SInt16 doDither, SInt16 compressAgain, ProgressProcRecordPtr progressProc, CodecType cType, CompressorComponent codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompressPictureFile(SInt16 srcRefNum, SInt16 dstRefNum, CodecQ quality, CodecType cType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FCompressPictureFile(SInt16 srcRefNum, SInt16 dstRefNum, SInt16 colorDepth, CTabHandle clut, CodecQ quality, SInt16 doDither, SInt16 compressAgain, ProgressProcRecordPtr progressProc, CodecType cType, CompressorComponent codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetPictureFileHeader(SInt16 refNum, Rect *frame, OpenCPicParams *header) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DrawPictureFile(SInt16 refNum, const Rect *frame, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DrawTrimmedPicture(PicHandle srcPicture, const Rect *frame, RgnHandle trimMask, SInt16 doDither, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DrawTrimmedPictureFile(SInt16 srcRefnum, const Rect *frame, RgnHandle trimMask, SInt16 doDither, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeThumbnailFromPicture(PicHandle picture, SInt16 colorDepth, PicHandle thumbnail, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeThumbnailFromPictureFile(SInt16 refNum, SInt16 colorDepth, PicHandle thumbnail, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeThumbnailFromPixMap(PixMapHandle src, const Rect *srcRect, SInt16 colorDepth, PicHandle thumbnail, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TrimImage(ImageDescriptionHandle desc, Ptr inData, SInt32 inBufferSize, DataProcRecordPtr dataProc, Ptr outData, SInt32 outBufferSize, FlushProcRecordPtr flushProc, Rect *trimRect, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ConvertImage(ImageDescriptionHandle srcDD, Ptr srcData, SInt16 colorDepth, CTabHandle clut, CodecQ accuracy, CodecQ quality, CodecType cType, CodecComponent codec, ImageDescriptionHandle dstDD, Ptr dstData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCompressedPixMapInfo(PixMapPtr pix, ImageDescriptionHandle *desc, Ptr *data, SInt32 *bufferSize, DataProcRecord *dataProc, ProgressProcRecord *progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCompressedPixMapInfo(PixMapPtr pix, ImageDescriptionHandle desc, Ptr data, SInt32 bufferSize, DataProcRecordPtr dataProc, ProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdPix(PixMapPtr src, const Rect *srcRect, MatrixRecordPtr matrix, SInt16 mode, RgnHandle mask, PixMapPtr matte, const Rect *matteRect, SInt16 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TransformRgn(MatrixRecordPtr mp, RgnHandle r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeFilePreview(SInt16 resRefNum, ProgressProcRecordPtr progress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddFilePreview(SInt16 resRefNum, OSType previewType, Handle previewData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    sfpItemPreviewAreaUser = 11,
    sfpItemPreviewStaticText = 12,
    sfpItemPreviewDividerUser = 13,
    sfpItemCreatePreviewButton = 14,
    sfpItemShowPreviewButton = 15,
};

extern void AlignScreenRect(Rect *rp, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AlignWindow(WindowPtr wp, Boolean front, const Rect *alignmentRect, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DragAlignedWindow(WindowPtr wp, Point startPt, Rect *boundsRect, Rect *alignmentRect, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 DragAlignedGrayRgn(RgnHandle theRgn, Point startPt, Rect *boundsRect, Rect *slopRect, SInt16 axis, ProcPtr actionProc, Rect *alignmentRect, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequenceDataRateParams(ImageSequence seqID, DataRateParamsPtr params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCSequenceFrameNumber(ImageSequence seqID, SInt32 frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QDErr NewImageGWorld(GWorldPtr *gworld, ImageDescription **idh, GWorldFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCSequenceDataRateParams(ImageSequence seqID, DataRateParamsPtr params) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCSequenceFrameNumber(ImageSequence seqID, SInt32 *frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetBestDeviceRect(GDHandle *gdh, Rect *rp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    identityMatrixType = 0,
    translateMatrixType = 1,
    scaleMatrixType = 2,
    scaleTranslateMatrixType = 3,
    linearMatrixType = 4,
    linearTranslateMatrixType = 5,
    perspectiveMatrixType = 6,
};

typedef UInt16 MatrixFlags;

extern SInt16 GetMatrixType(MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyMatrix(MatrixRecord *m1, MatrixRecord *m2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EqualMatrix(const MatrixRecord *m1, const MatrixRecord *m2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetIdentityMatrix(MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TranslateMatrix(MatrixRecord *m, Fixed deltaH, Fixed deltaV) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RotateMatrix(MatrixRecord *m, Fixed degrees, Fixed aboutX, Fixed aboutY) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ScaleMatrix(MatrixRecord *m, Fixed scaleX, Fixed scaleY, Fixed aboutX, Fixed aboutY) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SkewMatrix(MatrixRecord *m, Fixed skewX, Fixed skewY, Fixed aboutX, Fixed aboutY) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TransformFixedPoints(MatrixRecord *m, FixedPoint *fpt, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TransformPoints(MatrixRecord *mp, Point *pt1, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TransformFixedRect(MatrixRecord *m, FixedRect *fr, FixedPoint *fpp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TransformRect(MatrixRecord *m, Rect *r, FixedPoint *fpp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean InverseMatrix(MatrixRecord *m, MatrixRecord *im) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ConcatMatrix(MatrixRecord *a, MatrixRecord *b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RectMatrix(MatrixRecord *matrix, Rect *srcRect, Rect *dstRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MapMatrix(MatrixRecord *matrix, Rect *fromRect, Rect *toRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    gestaltCompressionMgr = 'icmp',
    codecInfoDoes1 = 1,
    codecInfoDoes2 = 2,
    codecInfoDoes4 = 4,
    codecInfoDoes8 = 8,
    codecInfoDoes16 = 16,
    codecInfoDoes32 = 32,
    codecInfoDoesDither = 64,
    codecInfoDoesStretch = 128,
    codecInfoDoesShrink = 256,
    codecInfoDoesMask = 512,
    codecInfoDoesTemporal = 1024,
    codecInfoDoesDouble = 2048,
    codecInfoDoesQuad = 4096,
    codecInfoDoesHalf = 8192,
    codecInfoDoesQuarter = 16384,
    codecInfoDoesRotate = 32768,
    codecInfoDoesHorizFlip = 65536,
    codecInfoDoesVertFlip = 131072,
    codecInfoDoesSkew = 262144,
    codecInfoDoesBlend = 524288,
    codecInfoDoesWarp = 1048576,
    codecInfoDoesRecompress = 2097152,
    codecInfoDoesSpool = 4194304,
    codecInfoDoesRateConstrain = 8388608,
    codecInfoDepth1 = 1,
    codecInfoDepth2 = 2,
    codecInfoDepth4 = 4,
    codecInfoDepth8 = 8,
    codecInfoDepth16 = 16,
    codecInfoDepth32 = 32,
    codecInfoDepth24 = 64,
    codecInfoDepth33 = 128,
    codecInfoDepth34 = 256,
    codecInfoDepth36 = 512,
    codecInfoDepth40 = 1024,
    codecInfoStoresClut = 2048,
    codecInfoDoesLossless = 4096,
    codecInfoSequenceSensitive = 8192,
    codecFlagUseImageBuffer = 1,
    codecFlagUseScreenBuffer = 2,
    codecFlagUpdatePrevious = 4,
    codecFlagNoScreenUpdate = 8,
    codecFlagWasCompressed = 16,
    codecFlagDontOffscreen = 32,
    codecFlagUpdatePreviousComp = 64,
    codecFlagForceKeyFrame = 128,
    codecFlagOnlyScreenUpdate = 256,
    codecFlagLiveGrab = 512,
    codecFlagDontUseNewImageBuffer = 1024,
    codecFlagInterlaceUpdate = 2048,
    codecFlagUsedNewImageBuffer = 16384,
    codecFlagUsedImageBuffer = 32768,
    codecMinimumDataSize = 32768,
    compressorComponentType = 'imco',
    decompressorComponentType = 'imdc',
    codecLosslessQuality = 1024,
    codecMaxQuality = 1023,
    codecMinQuality = 0,
    codecLowQuality = 256,
    codecNormalQuality = 512,
    codecHighQuality = 768,
    codecCompletionSource = 1,
    codecCompletionDest = 2,
    codecProgressOpen = 0,
    codecProgressUpdatePercent = 1,
    codecProgressClose = 2,
    defaultDither = 0,
    forceDither = 1,
    suppressDither = 2,
    gestaltQuickTime = 'qtim',
    MovieFileType = 'MooV',
    MediaHandlerType = 'mhlr',
    DataHandlerType = 'dhlr',
    VideoMediaType = 'vide',
    SoundMediaType = 'soun',
    TextMediaType = 'text',
    GenericMediaType = 'gnrc',
    DoTheRightThing = 0,
    MovieControllerComponentType = 'play',
    sgClipType = 'clip',
    sgMatrixType = 'mtrx',
    videoDigitizerComponentType = 'vdig',
    ntscIn = 0,
    palIn = 1,
    secamIn = 2,
    compositeIn = 0,
    sVideoIn = 1,
    rgbComponentIn = 2,
    vdPlayThruOff = 0,
    vdPlayThruOn = 1,
    vdDigitizerBW = 0,
    vdDigitizerRGB = 1,
    vdBroadcastMode = 0,
    vdVTRMode = 1,
    vdUseAnyField = 0,
    vdUseOddField = 1,
    vdUseEvenField = 2,
    vdTypeBasic = 0,
    vdTypeAlpha = 1,
    vdTypeMask = 2,
    vdTypeKey = 3,
    noMoreKeyColors = -2205,
    badDepth = -2207,
    noDMA = -2208,
    badCallOrder = -2209,
    digiInDoesNTSC = 1,
    digiInDoesPAL = 2,
    digiInDoesSECAM = 4,
    digiInDoesGenLock = 128,
    digiInDoesComposite = 256,
    digiInDoesSVideo = 512,
    digiInDoesComponent = 1024,
    digiInVTR_Broadcast = 2048,
    digiInDoesColor = 4096,
    digiInDoesBW = 8192,
    digiInSignalLock = -2147483648,
    digiOutDoes1 = 1,
    digiOutDoes2 = 2,
    digiOutDoes4 = 4,
    digiOutDoes8 = 8,
    digiOutDoes16 = 16,
    digiOutDoes32 = 32,
    digiOutDoesDither = 64,
    digiOutDoesStretch = 128,
    digiOutDoesShrink = 256,
    digiOutDoesMask = 512,
    digiOutDoesDouble = 2048,
    digiOutDoesQuad = 4096,
    digiOutDoesQuarter = 8192,
    digiOutDoesSixteenth = 16384,
    digiOutDoesRotate = 32768,
    digiOutDoesHorizFlip = 65536,
    digiOutDoesVertFlip = 131072,
    digiOutDoesSkew = 262144,
    digiOutDoesBlend = 524288,
    digiOutDoesWarp = 1048576,
    digiOutDoesHW_DMA = 2097152,
    digiOutDoesHWPlayThru = 4194304,
    digiOutDoesILUT = 8388608,
    digiOutDoesKeyColor = 16777216,
    digiOutDoesAsyncGrabs = 33554432,
    digiOutDoesUnreadableScreenBits = 67108864,
    digiOutDoesCompress = 134217728,
    digiOutDoesCompressOnly = 268435456,
    digiOutDoesPlayThruDuringCompress = 536870912,
    StandardCompressionType = 'scdi',
    StandardCompressionSubType = 'imag',
    scListEveryCodec = 2,
    scAllowZeroFrameRate = 4,
    scAllowZeroKeyFrameRate = 8,
    scShowBestDepth = 16,
    scUseMovableModal = 32,
    scPreferCropping = 1,
    scPreferScaling = 2,
    scPreferScalingAndCropping = 3,
    scTestImageWidth = 80,
    scTestImageHeight = 80,
    scOKItem = 1,
    scCancelItem = 2,
    scCustomItem = 3,
    scUserCancelled = 1,
    scPositionRect = 2,
    scPositionDialog = 3,
    scSetTestImagePictHandle = 4,
    scSetTestImagePictFile = 5,
    scSetTestImagePixMap = 6,
    scGetBestDeviceRect = 7,
    scRequestImageSettings = 10,
    scCompressImage = 11,
    scCompressPicture = 12,
    scCompressPictureFile = 13,
    scRequestSequenceSettings = 14,
    scCompressSequenceBegin = 15,
    scCompressSequenceFrame = 16,
    scCompressSequenceEnd = 17,
    scDefaultPictFileSettings = 19,
    scDefaultPixMapSettings = 20,
    scGetInfo = 21,
    scSetInfo = 22,
    scNewGWorld = 23,
    scSpatialSettingsType = 1936749676,
    scTemporalSettingsType = 1953526380,
    scDataRateSettingsType = 1685217652,
    scColorTableType = 1668052340,
    scProgressProcType = 1886547815,
    scExtendedProcsType = 2020635235,
    scPreferenceFlagsType = 1886545254,
    scSettingsStateType = 1936946273,
    scSequenceIDType = 1936028021,
    scWindowPositionType = 2003723383,
    scCodecFlagsType = 1667656807,
    scGetCompression = 1,
    scShowMotionSettings = 1,
    scSettingsChangedItem = -1,
    MovieImportType = 'eat ',
    MovieExportType = 'spit',
    ShowFilePreviewComponentType = 'pnot',
    codecGetCodecInfo = 0,
    codecGetCompressionTime = 1,
    codecGetMaxCompressionSize = 2,
    codecPreCompress = 3,
    codecBandCompress = 4,
    codecPreDecompress = 5,
    codecBandDecompress = 6,
    codecCDSequenceBusy = 7,
    codecGetCompressedImageSize = 8,
    codecGetSimilarity = 9,
    codecTrimImage = 10,
    codecCanScale = 1,
    codecCanMask = 2,
    codecCanMatte = 4,
    codecCanTransform = 8,
    codecCanTransferMode = 16,
    codecCanCopyPrev = 32,
    codecCanSpool = 64,
    codecCanClipVertical = 128,
    codecCanClipRectangular = 256,
    codecCanRemapColor = 512,
    codecCanFastDither = 1024,
    codecCanSrcExtract = 2048,
    codecCanCopyPrevComp = 4096,
    codecCanAsync = 8192,
    codecCanMakeMask = 16384,
    codecCanShift = 32768,
    codecConditionFirstBand = 1,
    codecConditionLastBand = 2,
    codecConditionFirstFrame = 4,
    codecConditionNewDepth = 8,
    codecConditionNewTransform = 16,
    codecConditionNewSrcRect = 32,
    codecConditionNewMask = 64,
    codecConditionNewMatte = 128,
    codecConditionNewTransferMode = 256,
    codecConditionNewClut = 512,
    codecConditionNewAccuracy = 1024,
    codecConditionNewDestination = 2048,
    codecConditionCodecChangedMask = -2147483648,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __IMAGECOMPRESSION__ */
