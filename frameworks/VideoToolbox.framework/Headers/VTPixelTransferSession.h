/*
 * VTPixelTransferSession.h: a session that copies and converts pixel buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTPIXELTRANSFERSESSION_H
#define VTPIXELTRANSFERSESSION_H

#include <VideoToolbox/VTBase.h>
#include <VideoToolbox/VTSession.h>
#include <VideoToolbox/VTErrors.h>
#include <VideoToolbox/VTPixelTransferProperties.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A pixel transfer session. */
typedef struct OpaqueVTPixelTransferSession *VTPixelTransferSessionRef;

/* Make a pixel transfer session. */
VT_EXPORT OSStatus VTPixelTransferSessionCreate(CFAllocatorRef allocator, VTPixelTransferSessionRef *pixelTransferSessionOut) VT_AVAILABLE_10_8;
/* Stop the session. */
VT_EXPORT void VTPixelTransferSessionInvalidate(VTPixelTransferSessionRef session) VT_AVAILABLE_10_8;
/* Return the type identifier of a pixel transfer session. */
VT_EXPORT CFTypeID VTPixelTransferSessionGetTypeID(void) VT_AVAILABLE_10_8;
/* Copy and convert SOURCEBUFFER into DESTINATIONBUFFER. */
VT_EXPORT OSStatus VTPixelTransferSessionTransferImage(VTPixelTransferSessionRef session, CVPixelBufferRef sourceBuffer, CVPixelBufferRef destinationBuffer) VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
