/*
 * VTDecompressionSession.h: a session that decompresses video frames.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTDECOMPRESSIONSESSION_H
#define VTDECOMPRESSIONSESSION_H

#include <VideoToolbox/VTBase.h>
#include <VideoToolbox/VTSession.h>
#include <VideoToolbox/VTErrors.h>
#include <VideoToolbox/VTDecompressionProperties.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A decompression session. */
typedef struct OpaqueVTDecompressionSession *VTDecompressionSessionRef;

/* The function that receives each decompressed frame. */
typedef void (*VTDecompressionOutputCallback)(void *decompressionOutputRefCon, void *sourceFrameRefCon, OSStatus status, VTDecodeInfoFlags infoFlags, CVImageBufferRef imageBuffer, CMTime presentationTimeStamp, CMTime presentationDuration);

/* The callback function and its argument. */
struct VTDecompressionOutputCallbackRecord {
	VTDecompressionOutputCallback decompressionOutputCallback;
	void *decompressionOutputRefCon;
};
typedef struct VTDecompressionOutputCallbackRecord VTDecompressionOutputCallbackRecord;

/* Make a decompression session. */
VT_EXPORT OSStatus VTDecompressionSessionCreate(CFAllocatorRef allocator, CMVideoFormatDescriptionRef videoFormatDescription, CFDictionaryRef videoDecoderSpecification, CFDictionaryRef destinationImageBufferAttributes, const VTDecompressionOutputCallbackRecord *outputCallback, VTDecompressionSessionRef *decompressionSessionOut) VT_AVAILABLE_10_8;
/* Stop the session. */
VT_EXPORT void VTDecompressionSessionInvalidate(VTDecompressionSessionRef session) VT_AVAILABLE_10_8;
/* Return the type identifier of a decompression session. */
VT_EXPORT CFTypeID VTDecompressionSessionGetTypeID(void) VT_AVAILABLE_10_8;
/* Decompress the frames of SAMPLEBUFFER. */
VT_EXPORT OSStatus VTDecompressionSessionDecodeFrame(VTDecompressionSessionRef session, CMSampleBufferRef sampleBuffer, VTDecodeFrameFlags decodeFlags, void *sourceFrameRefCon, VTDecodeInfoFlags *infoFlagsOut) VT_AVAILABLE_10_8;
/* Output the frames that the decoder keeps for reordering. */
VT_EXPORT OSStatus VTDecompressionSessionFinishDelayedFrames(VTDecompressionSessionRef session) VT_AVAILABLE_10_8;
/* Return true when the session can decode frames of NEWFORMATDESC. */
VT_EXPORT Boolean VTDecompressionSessionCanAcceptFormatDescription(VTDecompressionSessionRef session, CMFormatDescriptionRef newFormatDesc) VT_AVAILABLE_10_8;
/* Wait until all the asynchronous frames are output. */
VT_EXPORT OSStatus VTDecompressionSessionWaitForAsynchronousFrames(VTDecompressionSessionRef session) VT_AVAILABLE_10_8;
/* Copy a black pixel buffer in the format of the output. */
VT_EXPORT OSStatus VTDecompressionSessionCopyBlackPixelBuffer(VTDecompressionSessionRef session, CVPixelBufferRef *pixelBufferOut) VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
