/*
 * VTErrors.h: the errors and flags of Video Toolbox.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTERRORS_H
#define VTERRORS_H

#include <VideoToolbox/VTBase.h>

/* The error codes. */
enum {
	kVTPropertyNotSupportedErr = -12900,
	kVTPropertyReadOnlyErr = -12901,
	kVTParameterErr = -12902,
	kVTInvalidSessionErr = -12903,
	kVTAllocationFailedErr = -12904,
	kVTPixelTransferNotSupportedErr = -12905,
	kVTCouldNotFindVideoDecoderErr = -12906,
	kVTCouldNotCreateInstanceErr = -12907,
	kVTCouldNotFindVideoEncoderErr = -12908,
	kVTVideoDecoderBadDataErr = -12909,
	kVTVideoDecoderUnsupportedDataFormatErr = -12910,
	kVTVideoDecoderMalfunctionErr = -12911,
	kVTVideoEncoderMalfunctionErr = -12912,
	kVTVideoDecoderNotAvailableNowErr = -12913,
	kVTImageRotationNotSupportedErr = -12914,
	kVTVideoEncoderNotAvailableNowErr = -12915,
	kVTFormatDescriptionChangeNotSupportedErr = -12916,
	kVTInsufficientSourceColorDataErr = -12917,
	kVTCouldNotCreateColorCorrectionDataErr = -12918,
	kVTColorSyncTransformConvertFailedErr = -12919,
	kVTVideoDecoderAuthorizationErr = -12210,
	kVTVideoEncoderAuthorizationErr = -12211,
	kVTColorCorrectionPixelTransferFailedErr = -12212
};

/* The flags of a decode request. */
enum {
	kVTDecodeFrame_EnableAsynchronousDecompression = 1 << 0,
	kVTDecodeFrame_DoNotOutputFrame = 1 << 1,
	kVTDecodeFrame_1xRealTimePlayback = 1 << 2,
	kVTDecodeFrame_EnableTemporalProcessing = 1 << 3
};
typedef uint32_t VTDecodeFrameFlags;

/* The flags of a decoded frame. */
enum {
	kVTDecodeInfo_Asynchronous = 1UL << 0,
	kVTDecodeInfo_FrameDropped = 1UL << 1
};
typedef UInt32 VTDecodeInfoFlags;

/* The flags of an encoded frame. */
enum {
	kVTEncodeInfo_Asynchronous = 1UL << 0,
	kVTEncodeInfo_FrameDropped = 1UL << 1
};
typedef UInt32 VTEncodeInfoFlags;

#endif
