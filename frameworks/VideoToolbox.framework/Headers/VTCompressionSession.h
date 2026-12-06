/*
 * VTCompressionSession.h: a session that compresses video frames.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTCOMPRESSIONSESSION_H
#define VTCOMPRESSIONSESSION_H

#include <VideoToolbox/VTBase.h>
#include <VideoToolbox/VTSession.h>
#include <VideoToolbox/VTErrors.h>
#include <VideoToolbox/VTCompressionProperties.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A compression session. */
typedef struct OpaqueVTCompressionSession *VTCompressionSessionRef;

/* The function that receives each compressed frame. */
typedef void (*VTCompressionOutputCallback)(void *outputCallbackRefCon, void *sourceFrameRefCon, OSStatus status, VTEncodeInfoFlags infoFlags, CMSampleBufferRef sampleBuffer);

/* Make a compression session. */
VT_EXPORT OSStatus VTCompressionSessionCreate(CFAllocatorRef allocator, int32_t width, int32_t height, CMVideoCodecType codecType, CFDictionaryRef encoderSpecification, CFDictionaryRef sourceImageBufferAttributes, CFAllocatorRef compressedDataAllocator, VTCompressionOutputCallback outputCallback, void *outputCallbackRefCon, VTCompressionSessionRef *compressionSessionOut) VT_AVAILABLE_10_8;
/* Stop the session. */
VT_EXPORT void VTCompressionSessionInvalidate(VTCompressionSessionRef session) VT_AVAILABLE_10_8;
/* Return the type identifier of a compression session. */
VT_EXPORT CFTypeID VTCompressionSessionGetTypeID(void) VT_AVAILABLE_10_8;
/* Return a pool of pixel buffers for the source frames. */
VT_EXPORT CVPixelBufferPoolRef VTCompressionSessionGetPixelBufferPool(VTCompressionSessionRef session) VT_AVAILABLE_10_8;
/* Compress a frame. */
VT_EXPORT OSStatus VTCompressionSessionEncodeFrame(VTCompressionSessionRef session, CVImageBufferRef imageBuffer, CMTime presentationTimeStamp, CMTime duration, CFDictionaryRef frameProperties, void *sourceFrameRefCon, VTEncodeInfoFlags *infoFlagsOut) VT_AVAILABLE_10_8;
/* Output the frames up to COMPLETEUNTILPRESENTATIONTIMESTAMP. */
VT_EXPORT OSStatus VTCompressionSessionCompleteFrames(VTCompressionSessionRef session, CMTime completeUntilPresentationTimeStamp) VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
