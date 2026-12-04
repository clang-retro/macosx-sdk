/*
 * AudioFile.h: read and write audio files.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioFile_h__
#define __AudioFile_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <CoreAudio/CoreAudioTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The audio file types. */
typedef UInt32 AudioFileTypeID;
enum {
	kAudioFileAIFFType = 'AIFF',
	kAudioFileAIFCType = 'AIFC',
	kAudioFileWAVEType = 'WAVE',
	kAudioFileSoundDesigner2Type = 'Sd2f',
	kAudioFileNextType = 'NeXT',
	kAudioFileMP3Type = 'MPG3',
	kAudioFileMP2Type = 'MPG2',
	kAudioFileMP1Type = 'MPG1',
	kAudioFileAC3Type = 'ac-3',
	kAudioFileAAC_ADTSType = 'adts',
	kAudioFileMPEG4Type = 'mp4f',
	kAudioFileM4AType = 'm4af',
	kAudioFileCAFType = 'caff',
	kAudioFile3GPType = '3gpp',
	kAudioFile3GP2Type = '3gp2',
	kAudioFileAMRType = 'amrf'
};

/* The error codes of the audio file functions. */
enum {
	kAudioFileUnspecifiedError = 'wht?',
	kAudioFileUnsupportedFileTypeError = 'typ?',
	kAudioFileUnsupportedDataFormatError = 'fmt?',
	kAudioFileUnsupportedPropertyError = 'pty?',
	kAudioFileBadPropertySizeError = '!siz',
	kAudioFilePermissionsError = 'prm?',
	kAudioFileNotOptimizedError = 'optm',
	kAudioFileInvalidChunkError = 'chk?',
	kAudioFileDoesNotAllow64BitDataSizeError = 'off?',
	kAudioFileInvalidPacketOffsetError = 'pck?',
	kAudioFileInvalidFileError = 'dta?',
	kAudioFileOperationNotSupportedError = 0x6F703F3F, /* 'op??' */
	kAudioFileNotOpenError = -38,
	kAudioFileEndOfFileError = -39,
	kAudioFilePositionError = -40,
	kAudioFileFileNotFoundError = -43
};

/* The flags of the create functions. */
enum {
	kAudioFileFlags_EraseFile = 1,
	kAudioFileFlags_DontPageAlignAudioData = 2
};

/* The permissions of the open functions. */
enum {
	kAudioFileReadPermission = 0x01,
	kAudioFileWritePermission = 0x02,
	kAudioFileReadWritePermission = 0x03
};

/* An open audio file. */
typedef struct OpaqueAudioFileID *AudioFileID;
typedef UInt32 AudioFilePropertyID;

/* The loop directions. */
enum {
	kAudioFileLoopDirection_NoLooping = 0,
	kAudioFileLoopDirection_Forward = 1,
	kAudioFileLoopDirection_ForwardAndBackward = 2,
	kAudioFileLoopDirection_Backward = 3
};

/* A SMPTE time of a marker. */
typedef struct AudioFile_SMPTE_Time {
	SInt8 mHours;
	UInt8 mMinutes;
	UInt8 mSeconds;
	UInt8 mFrames;
	UInt32 mSubFrameSampleOffset;
} AudioFile_SMPTE_Time;

/* The marker types. */
enum {
	kAudioFileMarkerType_Generic = 0
};

/* A marker. */
typedef struct AudioFileMarker {
	Float64 mFramePosition;
	CFStringRef mName;
	SInt32 mMarkerID;
	AudioFile_SMPTE_Time mSMPTETime;
	UInt32 mType;
	UInt16 mReserved;
	UInt16 mChannel;
} AudioFileMarker;

/* A list of markers. */
typedef struct AudioFileMarkerList {
	UInt32 mSMPTE_TimeType;
	UInt32 mNumberMarkers;
	AudioFileMarker mMarkers[1];
} AudioFileMarkerList;

/* The region flags. */
enum {
	kAudioFileRegionFlag_LoopEnable = 1,
	kAudioFileRegionFlag_PlayForward = 2,
	kAudioFileRegionFlag_PlayBackward = 4
};

/* A region: a set of markers. */
typedef struct AudioFileRegion {
	UInt32 mRegionID;
	CFStringRef mName;
	UInt32 mFlags;
	UInt32 mNumberMarkers;
	AudioFileMarker mMarkers[1];
} AudioFileRegion;

/* A list of regions. */
typedef struct AudioFileRegionList {
	UInt32 mSMPTE_TimeType;
	UInt32 mNumberRegions;
	AudioFileRegion mRegions[1];
} AudioFileRegionList;

/* A frame to packet translation. */
typedef struct AudioFramePacketTranslation {
	SInt64 mFrame;
	SInt64 mPacket;
	UInt32 mFrameOffsetInPacket;
} AudioFramePacketTranslation;

/* The flags of a byte to packet translation. */
enum {
	kBytePacketTranslationFlag_IsEstimate = 1
};

/* A byte to packet translation. */
typedef struct AudioBytePacketTranslation {
	SInt64 mByte;
	SInt64 mPacket;
	UInt32 mByteOffsetInPacket;
	UInt32 mFlags;
} AudioBytePacketTranslation;

/* The valid frames, priming frames and remainder frames of a file. */
typedef struct AudioFilePacketTableInfo {
	SInt64 mNumberValidFrames;
	SInt32 mPrimingFrames;
	SInt32 mRemainderFrames;
} AudioFilePacketTableInfo;

/* The keys of the info dictionary. */
#define kAFInfoDictionary_Artist "artist"
#define kAFInfoDictionary_Album "album"
#define kAFInfoDictionary_Tempo "tempo"
#define kAFInfoDictionary_KeySignature "key signature"
#define kAFInfoDictionary_TimeSignature "time signature"
#define kAFInfoDictionary_TrackNumber "track number"
#define kAFInfoDictionary_Year "year"
#define kAFInfoDictionary_Composer "composer"
#define kAFInfoDictionary_Lyricist "lyricist"
#define kAFInfoDictionary_Genre "genre"
#define kAFInfoDictionary_Title "title"
#define kAFInfoDictionary_RecordedDate "recorded date"
#define kAFInfoDictionary_Comments "comments"
#define kAFInfoDictionary_Copyright "copyright"
#define kAFInfoDictionary_SourceEncoder "source encoder"
#define kAFInfoDictionary_EncodingApplication "encoding application"
#define kAFInfoDictionary_NominalBitRate "nominal bit rate"
#define kAFInfoDictionary_ChannelLayout "channel layout"
#define kAFInfoDictionary_ApproximateDurationInSeconds "approximate duration in seconds"

/* The properties of an audio file. */
enum {
	kAudioFilePropertyFileFormat = 'ffmt',
	kAudioFilePropertyDataFormat = 'dfmt',
	kAudioFilePropertyIsOptimized = 'optm',
	kAudioFilePropertyMagicCookieData = 'mgic',
	kAudioFilePropertyAudioDataByteCount = 'bcnt',
	kAudioFilePropertyAudioDataPacketCount = 'pcnt',
	kAudioFilePropertyMaximumPacketSize = 'psze',
	kAudioFilePropertyDataOffset = 'doff',
	kAudioFilePropertyChannelLayout = 'cmap',
	kAudioFilePropertyDeferSizeUpdates = 'dszu',
	kAudioFilePropertyDataFormatName = 'fnme',
	kAudioFilePropertyMarkerList = 'mkls',
	kAudioFilePropertyRegionList = 'rgls',
	kAudioFilePropertyPacketToFrame = 'pkfr',
	kAudioFilePropertyFrameToPacket = 'frpk',
	kAudioFilePropertyPacketToByte = 'pkby',
	kAudioFilePropertyByteToPacket = 'bypk',
	kAudioFilePropertyChunkIDs = 'chid',
	kAudioFilePropertyInfoDictionary = 'info',
	kAudioFilePropertyPacketTableInfo = 'pnfo',
	kAudioFilePropertyFormatList = 'flst',
	kAudioFilePropertyPacketSizeUpperBound = 'pkub',
	kAudioFilePropertyReserveDuration = 'rsrv',
	kAudioFilePropertyEstimatedDuration = 'edur',
	kAudioFilePropertyBitRate = 'brat',
	kAudioFilePropertyID3Tag = 'id3t'
};

/* The global information properties. */
enum {
	kAudioFileGlobalInfo_ReadableTypes = 'afrf',
	kAudioFileGlobalInfo_WritableTypes = 'afwf',
	kAudioFileGlobalInfo_FileTypeName = 'ftnm',
	kAudioFileGlobalInfo_AvailableStreamDescriptionsForFormat = 'sdid',
	kAudioFileGlobalInfo_AvailableFormatIDs = 'fmid',
	kAudioFileGlobalInfo_AllExtensions = 'alxt',
	kAudioFileGlobalInfo_AllHFSTypeCodes = 'ahfs',
	kAudioFileGlobalInfo_AllUTIs = 'auti',
	kAudioFileGlobalInfo_AllMIMETypes = 'amim',
	kAudioFileGlobalInfo_ExtensionsForType = 'fext',
	kAudioFileGlobalInfo_HFSTypeCodesForType = 'fhfs',
	kAudioFileGlobalInfo_UTIsForType = 'futi',
	kAudioFileGlobalInfo_MIMETypesForType = 'fmim',
	kAudioFileGlobalInfo_TypesForMIMEType = 'tmim',
	kAudioFileGlobalInfo_TypesForUTI = 'tuti',
	kAudioFileGlobalInfo_TypesForHFSTypeCode = 'thfs',
	kAudioFileGlobalInfo_TypesForExtension = 'text'
};

/* A file type and a data format ID. */
typedef struct AudioFileTypeAndFormatID {
	AudioFileTypeID mFileType;
	UInt32 mFormatID;
} AudioFileTypeAndFormatID;

typedef OSStatus (*AudioFile_ReadProc)(void *inClientData, SInt64 inPosition, UInt32 requestCount, void *buffer, UInt32 *actualCount);
typedef OSStatus (*AudioFile_WriteProc)(void *inClientData, SInt64 inPosition, UInt32 requestCount, const void *buffer, UInt32 *actualCount);
typedef SInt64 (*AudioFile_GetSizeProc)(void *inClientData);
typedef OSStatus (*AudioFile_SetSizeProc)(void *inClientData, SInt64 inSize);

extern OSStatus AudioFileCreateWithURL(CFURLRef inFileRef, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileOpenURL(CFURLRef inFileRef, SInt8 inPermissions, AudioFileTypeID inFileTypeHint, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileCreate(const FSRef *inParentRef, CFStringRef inFileName, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, FSRef *outNewFileRef, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileInitialize(const FSRef *inFileRef, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileOpen(const FSRef *inFileRef, SInt8 inPermissions, AudioFileTypeID inFileTypeHint, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileInitializeWithCallbacks(void *inClientData, AudioFile_ReadProc inReadFunc, AudioFile_WriteProc inWriteFunc, AudioFile_GetSizeProc inGetSizeFunc, AudioFile_SetSizeProc inSetSizeFunc, AudioFileTypeID inFileType, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioFileOpenWithCallbacks(void *inClientData, AudioFile_ReadProc inReadFunc, AudioFile_WriteProc inWriteFunc, AudioFile_GetSizeProc inGetSizeFunc, AudioFile_SetSizeProc inSetSizeFunc, AudioFileTypeID inFileTypeHint, AudioFileID *outAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioFileClose(AudioFileID inAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileOptimize(AudioFileID inAudioFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileReadBytes(AudioFileID inAudioFile, Boolean inUseCache, SInt64 inStartingByte, UInt32 *ioNumBytes, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileWriteBytes(AudioFileID inAudioFile, Boolean inUseCache, SInt64 inStartingByte, UInt32 *ioNumBytes, const void *inBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileReadPackets(AudioFileID inAudioFile, Boolean inUseCache, UInt32 *outNumBytes, AudioStreamPacketDescription *outPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Read packets of audio data. ioNumBytes gives the size of outBuffer and gets the number of bytes read. */
extern OSStatus AudioFileReadPacketData(AudioFileID inAudioFile, Boolean inUseCache, UInt32 *ioNumBytes, AudioStreamPacketDescription *outPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
extern OSStatus AudioFileWritePackets(AudioFileID inAudioFile, Boolean inUseCache, UInt32 inNumBytes, const AudioStreamPacketDescription *inPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, const void *inBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileCountUserData(AudioFileID inAudioFile, UInt32 inUserDataID, UInt32 *outNumberItems) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileGetUserDataSize(AudioFileID inAudioFile, UInt32 inUserDataID, UInt32 inIndex, UInt32 *outUserDataSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileGetUserData(AudioFileID inAudioFile, UInt32 inUserDataID, UInt32 inIndex, UInt32 *ioUserDataSize, void *outUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileSetUserData(AudioFileID inAudioFile, UInt32 inUserDataID, UInt32 inIndex, UInt32 inUserDataSize, const void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileRemoveUserData(AudioFileID inAudioFile, UInt32 inUserDataID, UInt32 inIndex) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileGetPropertyInfo(AudioFileID inAudioFile, AudioFilePropertyID inPropertyID, UInt32 *outDataSize, UInt32 *isWritable) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileGetProperty(AudioFileID inAudioFile, AudioFilePropertyID inPropertyID, UInt32 *ioDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileSetProperty(AudioFileID inAudioFile, AudioFilePropertyID inPropertyID, UInt32 inDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioFileGetGlobalInfoSize(AudioFilePropertyID inPropertyID, UInt32 inSpecifierSize, void *inSpecifier, UInt32 *outDataSize) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioFileGetGlobalInfo(AudioFilePropertyID inPropertyID, UInt32 inSpecifierSize, void *inSpecifier, UInt32 *ioDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
