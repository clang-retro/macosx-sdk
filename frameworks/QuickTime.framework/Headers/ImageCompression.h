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

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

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

struct MovieRecord {
    SInt32 data[1];
};

typedef MovieRecord *Movie;

typedef SInt32 QTAtom;

typedef SInt32 QTAtomType;

typedef SInt32 QTAtomID;

typedef Handle QTAtomContainer;

struct MatrixRecord {
    Fixed matrix[3][3];
};

typedef MatrixRecord *MatrixRecordPtr;

typedef Component CompressorComponent;

typedef Component DecompressorComponent;

typedef OSType CodecType;

typedef UInt16 CodecFlags;

typedef UInt32 CodecQ;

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

typedef SInt32 ImageSequence;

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

typedef ImageDescription **ImageDescriptionHandle;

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
