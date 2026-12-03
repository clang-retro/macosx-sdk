/*
 * AudioCodec.h: the interface of the audio codec components (10.2 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio documentation.
 *
 * A codec is a Component Manager component that encodes or decodes
 * audio data. A client gives it input packets with
 * AudioCodecAppendInputData and gets output packets with
 * AudioCodecProduceOutputPackets.
 */
#ifndef __AudioCodec_h__
#define __AudioCodec_h__

#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A codec: an instance of its component. */
typedef ComponentInstance AudioCodec;
typedef UInt32 AudioCodecPropertyID;

/* The component types of codecs. */
enum {
	kAudioDecoderComponentType = 'adec',
	kAudioEncoderComponentType = 'aenc',
	kAudioUnityCodecComponentType = 'acdc'
};

/* The properties of a codec. */
enum {
	kAudioCodecPropertyNameCFString = 'lnam',
	kAudioCodecPropertyManufacturerCFString = 'lmak',
	kAudioCodecPropertyFormatCFString = 'lfor',
	kAudioCodecPropertyRequiresPacketDescription = 'pakd',
	kAudioCodecPropertyPacketFrameSize = 'pakf',
	kAudioCodecPropertyHasVariablePacketByteSizes = 'vpk?',
	kAudioCodecPropertyMaximumPacketByteSize = 'pakb',
	kAudioCodecPropertySupportedInputFormats = 'ifm#',
	kAudioCodecPropertySupportedOutputFormats = 'ofm#',
	kAudioCodecPropertyMagicCookie = 'kuki',
	kAudioCodecPropertyInputBufferSize = 'tbuf',
	kAudioCodecPropertyUsedInputBufferSize = 'ubuf',
	kAudioCodecPropertyIsInitialized = 'init',
	kAudioCodecPropertyCurrentInputFormat = 'ifmt',
	kAudioCodecPropertyCurrentOutputFormat = 'ofmt',
	kAudioCodecPropertyAvailableInputSampleRates = 'aisr',
	kAudioCodecPropertyAvailableOutputSampleRates = 'aosr',
	kAudioCodecPropertyQualitySetting = 'srcq',
	kAudioCodecPropertyCurrentTargetBitRate = 'brat',
	kAudioCodecPropertyAvailableBitRateRange = 'abrt',
	kAudioCodecPropertyMinimumNumberInputPackets = 'mnip',
	kAudioCodecPropertyMinimumNumberOutputPackets = 'mnop',
	kAudioCodecPropertyAvailableNumberChannels = 'cmnc',
	kAudioCodecPropertyPrimeMethod = 'prmm',
	kAudioCodecPropertyPrimeInfo = 'prim',
	kAudioCodecPropertyCurrentInputChannelLayout = 'icl ',
	kAudioCodecPropertyCurrentOutputChannelLayout = 'ocl ',
	kAudioCodecPropertyAvailableInputChannelLayouts = 'aicl',
	kAudioCodecPropertyAvailableOutputChannelLayouts = 'aocl',
	kAudioCodecPropertyZeroFramesPadded = 'pad0'
};

/* The status values of AudioCodecProduceOutputPackets. */
enum {
	kAudioCodecProduceOutputPacketFailure = 1,
	kAudioCodecProduceOutputPacketSuccess = 2,
	kAudioCodecProduceOutputPacketSuccessHasMore = 3,
	kAudioCodecProduceOutputPacketNeedsMoreInputData = 4,
	kAudioCodecProduceOutputPacketAtEOF = 5
};

/* The error codes. */
enum {
	kAudioCodecNoError = 0,
	kAudioCodecUnspecifiedError = 'what',
	kAudioCodecUnknownPropertyError = 'who?',
	kAudioCodecBadPropertySizeError = '!siz',
	kAudioCodecIllegalOperationError = 'nope',
	kAudioCodecUnsupportedFormatError = '!dat',
	kAudioCodecStateError = '!stt',
	kAudioCodecNotEnoughBufferSpaceError = '!buf'
};

extern OSStatus AudioCodecGetPropertyInfo(AudioCodec inCodec, AudioCodecPropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecGetProperty(AudioCodec inCodec, AudioCodecPropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecSetProperty(AudioCodec inCodec, AudioCodecPropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecInitialize(AudioCodec inCodec, const AudioStreamBasicDescription *inInputFormat, const AudioStreamBasicDescription *inOutputFormat, const void *inMagicCookie, UInt32 inMagicCookieByteSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecUninitialize(AudioCodec inCodec) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecAppendInputData(AudioCodec inCodec, const void *inInputData, UInt32 *ioInputDataByteSize, UInt32 *ioNumberPackets, const AudioStreamPacketDescription *inPacketDescription) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecProduceOutputPackets(AudioCodec inCodec, void *outOutputData, UInt32 *ioOutputDataByteSize, UInt32 *ioNumberPackets, AudioStreamPacketDescription *outPacketDescription, UInt32 *outStatus) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioCodecReset(AudioCodec inCodec) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* The Component Manager selectors of the functions. */
enum {
	kAudioCodecRange = 0x0000,
	kAudioCodecGetPropertyInfoSelect = 0x0001,
	kAudioCodecGetPropertySelect = 0x0002,
	kAudioCodecSetPropertySelect = 0x0003,
	kAudioCodecInitializeSelect = 0x0004,
	kAudioCodecUninitializeSelect = 0x0005,
	kAudioCodecAppendInputDataSelect = 0x0006,
	kAudioCodecProduceOutputDataSelect = 0x0007,
	kAudioCodecResetSelect = 0x0008
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Give the input packets of IOBUFFERLIST to INCODEC. OUTBYTESCONSUMED
   gets the number of bytes that the codec took (10.7). */
extern OSStatus AudioCodecAppendInputBufferList(AudioCodec inCodec, const AudioBufferList *ioBufferList, UInt32 *ioNumberPackets, const AudioStreamPacketDescription *inPacketDescription, UInt32 *outBytesConsumed) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Get output packets from INCODEC into IOBUFFERLIST. OUTSTATUS gets the
   state of the codec (10.7). */
extern OSStatus AudioCodecProduceOutputBufferList(AudioCodec inCodec, AudioBufferList *ioBufferList, UInt32 *ioNumberPackets, AudioStreamPacketDescription *outPacketDescription, UInt32 *outStatus) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
