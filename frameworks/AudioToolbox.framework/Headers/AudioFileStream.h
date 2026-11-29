/*
 * AudioFileStream.h: parse audio file data that arrives in parts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioFileStream_h__
#define __AudioFileStream_h__

#include <AvailabilityMacros.h>
#include <AudioToolbox/AudioFile.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The flags of the property listener. */
typedef UInt32 AudioFileStreamPropertyFlags;
enum {
	kAudioFileStreamPropertyFlag_PropertyIsCached = 1,
	kAudioFileStreamPropertyFlag_CacheProperty = 2
};

/* The flags of the parse function. */
typedef UInt32 AudioFileStreamParseFlags;
enum {
	kAudioFileStreamParseFlag_Discontinuity = 1
};

/* The flags of the seek function. */
typedef UInt32 AudioFileStreamSeekFlags;
enum {
	kAudioFileStreamSeekFlag_OffsetIsEstimated = 1
};

typedef UInt32 AudioFileStreamPropertyID;

/* An audio file stream parser. */
typedef struct OpaqueAudioFileStreamID *AudioFileStreamID;

typedef void (*AudioFileStream_PropertyListenerProc)(void *inClientData, AudioFileStreamID inAudioFileStream, AudioFileStreamPropertyID inPropertyID, UInt32 *ioFlags);
typedef void (*AudioFileStream_PacketsProc)(void *inClientData, UInt32 inNumberBytes, UInt32 inNumberPackets, const void *inInputData, AudioStreamPacketDescription *inPacketDescriptions);

/* The error codes of the audio file stream functions. */
enum {
	kAudioFileStreamError_UnsupportedFileType = 'typ?',
	kAudioFileStreamError_UnsupportedDataFormat = 'fmt?',
	kAudioFileStreamError_UnsupportedProperty = 'pty?',
	kAudioFileStreamError_BadPropertySize = '!siz',
	kAudioFileStreamError_NotOptimized = 'optm',
	kAudioFileStreamError_InvalidPacketOffset = 'pck?',
	kAudioFileStreamError_InvalidFile = 'dta?',
	kAudioFileStreamError_ValueUnknown = 'unk?',
	kAudioFileStreamError_DataUnavailable = 'more',
	kAudioFileStreamError_IllegalOperation = 'nope',
	kAudioFileStreamError_UnspecifiedError = 'wht?',
	kAudioFileStreamError_DiscontinuityCantRecover = 'dsc!'
};

/* The properties of an audio file stream. */
enum {
	kAudioFileStreamProperty_ReadyToProducePackets = 'redy',
	kAudioFileStreamProperty_FileFormat = 'ffmt',
	kAudioFileStreamProperty_DataFormat = 'dfmt',
	kAudioFileStreamProperty_FormatList = 'flst',
	kAudioFileStreamProperty_MagicCookieData = 'mgic',
	kAudioFileStreamProperty_AudioDataByteCount = 'bcnt',
	kAudioFileStreamProperty_AudioDataPacketCount = 'pcnt',
	kAudioFileStreamProperty_MaximumPacketSize = 'psze',
	kAudioFileStreamProperty_DataOffset = 'doff',
	kAudioFileStreamProperty_ChannelLayout = 'cmap',
	kAudioFileStreamProperty_PacketToFrame = 'pkfr',
	kAudioFileStreamProperty_FrameToPacket = 'frpk',
	kAudioFileStreamProperty_PacketToByte = 'pkby',
	kAudioFileStreamProperty_ByteToPacket = 'bypk',
	kAudioFileStreamProperty_PacketTableInfo = 'pnfo',
	kAudioFileStreamProperty_PacketSizeUpperBound = 'pkub',
	kAudioFileStreamProperty_AverageBytesPerPacket = 'abpp',
	kAudioFileStreamProperty_BitRate = 'brat'
};

extern OSStatus AudioFileStreamOpen(void *inClientData, AudioFileStream_PropertyListenerProc inPropertyListenerProc, AudioFileStream_PacketsProc inPacketsProc, AudioFileTypeID inFileTypeHint, AudioFileStreamID *outAudioFileStream) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamParseBytes(AudioFileStreamID inAudioFileStream, UInt32 inDataByteSize, const void *inData, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamSeek(AudioFileStreamID inAudioFileStream, SInt64 inPacketOffset, SInt64 *outDataByteOffset, UInt32 *ioFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamGetPropertyInfo(AudioFileStreamID inAudioFileStream, AudioFileStreamPropertyID inPropertyID, UInt32 *outPropertyDataSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamGetProperty(AudioFileStreamID inAudioFileStream, AudioFileStreamPropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamSetProperty(AudioFileStreamID inAudioFileStream, AudioFileStreamPropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileStreamClose(AudioFileStreamID inAudioFileStream) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
