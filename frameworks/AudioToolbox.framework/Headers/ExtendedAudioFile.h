/*
 * ExtendedAudioFile.h: read and write audio files with format conversion.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __ExtendedAudioFile_h__
#define __ExtendedAudioFile_h__

#include <AvailabilityMacros.h>
#include <AudioToolbox/AudioFile.h>
#include <AudioToolbox/AudioConverter.h>

#ifdef __cplusplus
extern "C" {
#endif

/* An extended audio file. */
typedef struct OpaqueExtAudioFile *ExtAudioFileRef;
typedef UInt32 ExtAudioFilePropertyID;

/* The properties of an extended audio file. */
enum {
	kExtAudioFileProperty_FileDataFormat = 'ffmt',
	kExtAudioFileProperty_FileChannelLayout = 'fclo',
	kExtAudioFileProperty_ClientDataFormat = 'cfmt',
	kExtAudioFileProperty_ClientChannelLayout = 'cclo',
	kExtAudioFileProperty_AudioConverter = 'acnv',
	kExtAudioFileProperty_AudioFile = 'afil',
	kExtAudioFileProperty_FileMaxPacketSize = 'fmps',
	kExtAudioFileProperty_ClientMaxPacketSize = 'cmps',
	kExtAudioFileProperty_FileLengthFrames = '#frm',
	kExtAudioFileProperty_ConverterConfig = 'accf',
	kExtAudioFileProperty_IOBufferSizeBytes = 'iobs',
	kExtAudioFileProperty_IOBuffer = 'iobf',
	kExtAudioFileProperty_PacketTable = 'xpti'
};

/* The error codes of the extended audio file functions. */
enum {
	kExtAudioFileError_InvalidProperty = -66561,
	kExtAudioFileError_InvalidPropertySize = -66562,
	kExtAudioFileError_NonPCMClientFormat = -66563,
	kExtAudioFileError_InvalidChannelMap = -66564,
	kExtAudioFileError_InvalidOperationOrder = -66565,
	kExtAudioFileError_InvalidDataFormat = -66566,
	kExtAudioFileError_MaxPacketSizeUnknown = -66567,
	kExtAudioFileError_InvalidSeek = -66568,
	kExtAudioFileError_AsyncWriteTooLarge = -66569,
	kExtAudioFileError_AsyncWriteBufferOverflow = -66570
};

extern OSStatus ExtAudioFileOpenURL(CFURLRef inURL, ExtAudioFileRef *outExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus ExtAudioFileCreateWithURL(CFURLRef inURL, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inStreamDesc, const AudioChannelLayout *inChannelLayout, UInt32 inFlags, ExtAudioFileRef *outExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus ExtAudioFileOpen(const FSRef *inFSRef, ExtAudioFileRef *outExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileWrapAudioFileID(AudioFileID inFileID, Boolean inForWriting, ExtAudioFileRef *outExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileCreateNew(const FSRef *inParentDir, CFStringRef inFileName, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inStreamDesc, const AudioChannelLayout *inChannelLayout, ExtAudioFileRef *outExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileDispose(ExtAudioFileRef inExtAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileRead(ExtAudioFileRef inExtAudioFile, UInt32 *ioNumberFrames, AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileWrite(ExtAudioFileRef inExtAudioFile, UInt32 inNumberFrames, const AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileWriteAsync(ExtAudioFileRef inExtAudioFile, UInt32 inNumberFrames, const AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileSeek(ExtAudioFileRef inExtAudioFile, SInt64 inFrameOffset) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileTell(ExtAudioFileRef inExtAudioFile, SInt64 *outFrameOffset) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileGetPropertyInfo(ExtAudioFileRef inExtAudioFile, ExtAudioFilePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileGetProperty(ExtAudioFileRef inExtAudioFile, ExtAudioFilePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus ExtAudioFileSetProperty(ExtAudioFileRef inExtAudioFile, ExtAudioFilePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
