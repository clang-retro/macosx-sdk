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
#include <QuickTime/ImageCompression.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CodecCapabilities CodecCapabilities;
typedef struct CodecCompressParams CodecCompressParams;
typedef struct CodecDecompressParams CodecDecompressParams;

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
