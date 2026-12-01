/*
 * VDADecoder.h: the hardware-accelerated H.264 decoder of Mac OS X
 * 10.6.3 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Decode Acceleration documentation.
 */
#ifndef VDADECODER_H
#define VDADECODER_H

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreVideo/CoreVideo.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The error codes of the decoder functions. */
enum {
	kVDADecoderNoErr = 0,
	kVDADecoderHardwareNotSupportedErr = -12470,
	kVDADecoderFormatNotSupportedErr = -12471,
	kVDADecoderConfigurationError = -12472,
	kVDADecoderDecoderFailedErr = -12473
};

/* The flags of VDADecoderDecode. */
enum {
	kVDADecoderDecodeFlags_DontEmitFrame = 1 << 0
};

/* The flags of VDADecoderFlush. */
enum {
	kVDADecoderFlush_EmitFrames = 1 << 0
};

/* A reference to a decoder. */
typedef struct OpaqueVDADecoder *VDADecoder;

/* The function that the decoder calls with each decoded frame. */
typedef void (*VDADecoderOutputCallback)(void *decompressionOutputRefCon, CFDictionaryRef frameInfo,
                                         OSStatus status, uint32_t infoFlags, CVImageBufferRef imageBuffer);

/* Make a decoder. */
extern OSStatus VDADecoderCreate(CFDictionaryRef decoderConfiguration,
                                 CFDictionaryRef destinationImageBufferAttributes,
                                 VDADecoderOutputCallback *outputCallback, void *decoderOutputCallbackRefcon,
                                 VDADecoder *decoderOut);

/* Decode one compressed frame. */
extern OSStatus VDADecoderDecode(VDADecoder decoder, uint32_t decodeFlags, CFTypeRef compressedBuffer,
                                 CFDictionaryRef frameInfo);

/* Finish or drop the frames that the decoder holds. */
extern OSStatus VDADecoderFlush(VDADecoder decoder, uint32_t flushFlags);

/* Release a decoder. */
extern OSStatus VDADecoderDestroy(VDADecoder decoder);

/* The keys of the decoder configuration dictionary. */
extern const CFStringRef kVDADecoderConfiguration_Height;
extern const CFStringRef kVDADecoderConfiguration_Width;
extern const CFStringRef kVDADecoderConfiguration_SourceFormat;
extern const CFStringRef kVDADecoderConfiguration_avcCData;

#if defined(__cplusplus)
}
#endif

#endif /* VDADECODER_H */
