/*
 * CoreAudioTypes.h: the data types of Core Audio.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio documentation.
 *
 * The types describe audio data (AudioStreamBasicDescription, buffers),
 * times (AudioTimeStamp, SMPTETime) and channel layouts. CoreAudio,
 * AudioUnit and AudioToolbox use them.
 */
#ifndef __CoreAudioTypes_h__
#define __CoreAudioTypes_h__

#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A range of values. */
typedef struct AudioValueRange {
	Float64 mMinimum;
	Float64 mMaximum;
} AudioValueRange;

/* The input and output data of a translation. */
typedef struct AudioValueTranslation {
	void *mInputData;
	UInt32 mInputDataSize;
	void *mOutputData;
	UInt32 mOutputDataSize;
} AudioValueTranslation;

/* A buffer of audio data with one or more interleaved channels. */
typedef struct AudioBuffer {
	UInt32 mNumberChannels;
	UInt32 mDataByteSize;
	void *mData;
} AudioBuffer;

/* A list of audio buffers. */
typedef struct AudioBufferList {
	UInt32 mNumberBuffers;
	AudioBuffer mBuffers[1];
} AudioBufferList;

/* The canonical sample types. */
typedef Float32 AudioSampleType;
typedef Float32 AudioUnitSampleType;

/* The format of audio data. */
typedef UInt32 AudioFormatID;
typedef UInt32 AudioFormatFlags;
typedef struct AudioStreamBasicDescription {
	Float64 mSampleRate;
	AudioFormatID mFormatID;
	AudioFormatFlags mFormatFlags;
	UInt32 mBytesPerPacket;
	UInt32 mFramesPerPacket;
	UInt32 mBytesPerFrame;
	UInt32 mChannelsPerFrame;
	UInt32 mBitsPerChannel;
	UInt32 mReserved;
} AudioStreamBasicDescription;

/* A sample rate of 0: any rate. */
#define kAudioStreamAnyRate 0.0

/* The format IDs. */
enum {
	kAudioFormatLinearPCM = 'lpcm',
	kAudioFormatAC3 = 'ac-3',
	kAudioFormat60958AC3 = 'cac3',
	kAudioFormatAppleIMA4 = 'ima4',
	kAudioFormatMPEG4AAC = 'aac ',
	kAudioFormatMPEG4CELP = 'celp',
	kAudioFormatMPEG4HVXC = 'hvxc',
	kAudioFormatMPEG4TwinVQ = 'twvq',
	kAudioFormatMACE3 = 'MAC3',
	kAudioFormatMACE6 = 'MAC6',
	kAudioFormatULaw = 'ulaw',
	kAudioFormatALaw = 'alaw',
	kAudioFormatQDesign = 'QDMC',
	kAudioFormatQDesign2 = 'QDM2',
	kAudioFormatQUALCOMM = 'Qclp',
	kAudioFormatMPEGLayer1 = '.mp1',
	kAudioFormatMPEGLayer2 = '.mp2',
	kAudioFormatMPEGLayer3 = '.mp3',
	kAudioFormatTimeCode = 'time',
	kAudioFormatMIDIStream = 'midi',
	kAudioFormatParameterValueStream = 'apvs',
	kAudioFormatAppleLossless = 'alac'
};

/* The format flags. */
enum {
	kAudioFormatFlagIsFloat = (1L << 0),
	kAudioFormatFlagIsBigEndian = (1L << 1),
	kAudioFormatFlagIsSignedInteger = (1L << 2),
	kAudioFormatFlagIsPacked = (1L << 3),
	kAudioFormatFlagIsAlignedHigh = (1L << 4),
	kAudioFormatFlagIsNonInterleaved = (1L << 5),
	kAudioFormatFlagIsNonMixable = (1L << 6),
	kAudioFormatFlagsAreAllClear = (1L << 31),

	kLinearPCMFormatFlagIsFloat = kAudioFormatFlagIsFloat,
	kLinearPCMFormatFlagIsBigEndian = kAudioFormatFlagIsBigEndian,
	kLinearPCMFormatFlagIsSignedInteger = kAudioFormatFlagIsSignedInteger,
	kLinearPCMFormatFlagIsPacked = kAudioFormatFlagIsPacked,
	kLinearPCMFormatFlagIsAlignedHigh = kAudioFormatFlagIsAlignedHigh,
	kLinearPCMFormatFlagIsNonInterleaved = kAudioFormatFlagIsNonInterleaved,
	kLinearPCMFormatFlagIsNonMixable = kAudioFormatFlagIsNonMixable,
	kLinearPCMFormatFlagsAreAllClear = kAudioFormatFlagsAreAllClear,

	kAppleLosslessFormatFlag_16BitSourceData = 1,
	kAppleLosslessFormatFlag_20BitSourceData = 2,
	kAppleLosslessFormatFlag_24BitSourceData = 3,
	kAppleLosslessFormatFlag_32BitSourceData = 4
};

/* The flags of the native byte order and of the canonical float format. */
enum {
#if defined(__BIG_ENDIAN__)
	kAudioFormatFlagsNativeEndian = kAudioFormatFlagIsBigEndian,
#else
	kAudioFormatFlagsNativeEndian = 0,
#endif
	kAudioFormatFlagsNativeFloatPacked = kAudioFormatFlagIsFloat | kAudioFormatFlagsNativeEndian | kAudioFormatFlagIsPacked
};

/* The location of one packet in a buffer of packets. */
typedef struct AudioStreamPacketDescription {
	SInt64 mStartOffset;
	UInt32 mVariableFramesInPacket;
	UInt32 mDataByteSize;
} AudioStreamPacketDescription;

/* A SMPTE time. */
typedef struct SMPTETime {
	SInt16 mSubframes;
	SInt16 mSubframeDivisor;
	UInt32 mCounter;
	UInt32 mType;
	UInt32 mFlags;
	SInt16 mHours;
	SInt16 mMinutes;
	SInt16 mSeconds;
	SInt16 mFrames;
} SMPTETime;

/* The SMPTE time types. */
enum {
	kSMPTETimeType24 = 0,
	kSMPTETimeType25 = 1,
	kSMPTETimeType30Drop = 2,
	kSMPTETimeType30 = 3,
	kSMPTETimeType2997 = 4,
	kSMPTETimeType2997Drop = 5,
	kSMPTETimeType60 = 6,
	kSMPTETimeType5994 = 7
};

/* The SMPTE time flags. */
enum {
	kSMPTETimeValid = (1L << 0),
	kSMPTETimeRunning = (1L << 1)
};

/* A time in several forms. mFlags tells which fields are valid. */
typedef struct AudioTimeStamp {
	Float64 mSampleTime;
	UInt64 mHostTime;
	Float64 mRateScalar;
	UInt64 mWordClockTime;
	SMPTETime mSMPTETime;
	UInt32 mFlags;
	UInt32 mReserved;
} AudioTimeStamp;

/* The flags of AudioTimeStamp. */
enum {
	kAudioTimeStampSampleTimeValid = (1L << 0),
	kAudioTimeStampHostTimeValid = (1L << 1),
	kAudioTimeStampRateScalarValid = (1L << 2),
	kAudioTimeStampWordClockTimeValid = (1L << 3),
	kAudioTimeStampSMPTETimeValid = (1L << 4),
	kAudioTimeStampSampleHostTimeValid = kAudioTimeStampSampleTimeValid | kAudioTimeStampHostTimeValid
};

/* The type, subtype and manufacturer of a codec or other class. */
typedef struct AudioClassDescription {
	OSType mType;
	OSType mSubType;
	OSType mManufacturer;
} AudioClassDescription;

/* The role of a channel. */
typedef UInt32 AudioChannelLabel;
enum {
	kAudioChannelLabel_Unknown = 0xFFFFFFFF,
	kAudioChannelLabel_Unused = 0,
	kAudioChannelLabel_UseCoordinates = 100,
	kAudioChannelLabel_Left = 1,
	kAudioChannelLabel_Right = 2,
	kAudioChannelLabel_Center = 3,
	kAudioChannelLabel_LFEScreen = 4,
	kAudioChannelLabel_LeftSurround = 5,
	kAudioChannelLabel_RightSurround = 6,
	kAudioChannelLabel_LeftCenter = 7,
	kAudioChannelLabel_RightCenter = 8,
	kAudioChannelLabel_CenterSurround = 9,
	kAudioChannelLabel_LeftSurroundDirect = 10,
	kAudioChannelLabel_RightSurroundDirect = 11,
	kAudioChannelLabel_TopCenterSurround = 12,
	kAudioChannelLabel_VerticalHeightLeft = 13,
	kAudioChannelLabel_VerticalHeightCenter = 14,
	kAudioChannelLabel_VerticalHeightRight = 15,
	kAudioChannelLabel_TopBackLeft = 16,
	kAudioChannelLabel_TopBackCenter = 17,
	kAudioChannelLabel_TopBackRight = 18,
	kAudioChannelLabel_RearSurroundLeft = 33,
	kAudioChannelLabel_RearSurroundRight = 34,
	kAudioChannelLabel_LeftWide = 35,
	kAudioChannelLabel_RightWide = 36,
	kAudioChannelLabel_LFE2 = 37,
	kAudioChannelLabel_LeftTotal = 38,
	kAudioChannelLabel_RightTotal = 39,
	kAudioChannelLabel_HearingImpaired = 40,
	kAudioChannelLabel_Narration = 41,
	kAudioChannelLabel_Mono = 42,
	kAudioChannelLabel_DialogCentricMix = 43,
	kAudioChannelLabel_CenterSurroundDirect = 44,
	kAudioChannelLabel_Ambisonic_W = 200,
	kAudioChannelLabel_Ambisonic_X = 201,
	kAudioChannelLabel_Ambisonic_Y = 202,
	kAudioChannelLabel_Ambisonic_Z = 203,
	kAudioChannelLabel_MS_Mid = 204,
	kAudioChannelLabel_MS_Side = 205,
	kAudioChannelLabel_XY_X = 206,
	kAudioChannelLabel_XY_Y = 207,
	kAudioChannelLabel_HeadphonesLeft = 301,
	kAudioChannelLabel_HeadphonesRight = 302,
	kAudioChannelLabel_ClickTrack = 304,
	kAudioChannelLabel_ForeignLanguage = 305,
	kAudioChannelLabel_Discrete = 400,
	kAudioChannelLabel_Discrete_0 = (1L << 16) | 0,
	kAudioChannelLabel_Discrete_1 = (1L << 16) | 1,
	kAudioChannelLabel_Discrete_2 = (1L << 16) | 2,
	kAudioChannelLabel_Discrete_3 = (1L << 16) | 3,
	kAudioChannelLabel_Discrete_4 = (1L << 16) | 4,
	kAudioChannelLabel_Discrete_5 = (1L << 16) | 5,
	kAudioChannelLabel_Discrete_6 = (1L << 16) | 6,
	kAudioChannelLabel_Discrete_7 = (1L << 16) | 7,
	kAudioChannelLabel_Discrete_8 = (1L << 16) | 8,
	kAudioChannelLabel_Discrete_9 = (1L << 16) | 9,
	kAudioChannelLabel_Discrete_10 = (1L << 16) | 10,
	kAudioChannelLabel_Discrete_11 = (1L << 16) | 11,
	kAudioChannelLabel_Discrete_12 = (1L << 16) | 12,
	kAudioChannelLabel_Discrete_13 = (1L << 16) | 13,
	kAudioChannelLabel_Discrete_14 = (1L << 16) | 14,
	kAudioChannelLabel_Discrete_15 = (1L << 16) | 15,
	kAudioChannelLabel_Discrete_65535 = (1L << 16) | 65535
};

/* The bits of a channel bitmap. */
enum {
	kAudioChannelBit_Left = (1L << 0),
	kAudioChannelBit_Right = (1L << 1),
	kAudioChannelBit_Center = (1L << 2),
	kAudioChannelBit_LFEScreen = (1L << 3),
	kAudioChannelBit_LeftSurround = (1L << 4),
	kAudioChannelBit_RightSurround = (1L << 5),
	kAudioChannelBit_LeftCenter = (1L << 6),
	kAudioChannelBit_RightCenter = (1L << 7),
	kAudioChannelBit_CenterSurround = (1L << 8),
	kAudioChannelBit_LeftSurroundDirect = (1L << 9),
	kAudioChannelBit_RightSurroundDirect = (1L << 10),
	kAudioChannelBit_TopCenterSurround = (1L << 11),
	kAudioChannelBit_VerticalHeightLeft = (1L << 12),
	kAudioChannelBit_VerticalHeightCenter = (1L << 13),
	kAudioChannelBit_VerticalHeightRight = (1L << 14),
	kAudioChannelBit_TopBackLeft = (1L << 15),
	kAudioChannelBit_TopBackCenter = (1L << 16),
	kAudioChannelBit_TopBackRight = (1L << 17)
};

/* The flags of the coordinates of a channel. */
enum {
	kAudioChannelFlags_AllOff = 0,
	kAudioChannelFlags_RectangularCoordinates = (1L << 0),
	kAudioChannelFlags_SphericalCoordinates = (1L << 1),
	kAudioChannelFlags_Meters = (1L << 2)
};

/* The indexes of mCoordinates. */
enum {
	kAudioChannelCoordinates_LeftRight = 0,
	kAudioChannelCoordinates_BackFront = 1,
	kAudioChannelCoordinates_DownUp = 2,
	kAudioChannelCoordinates_Azimuth = 0,
	kAudioChannelCoordinates_Elevation = 1,
	kAudioChannelCoordinates_Distance = 2
};

/*
 * A channel layout tag. The high 16 bits identify the layout, and the
 * low 16 bits give the number of channels.
 */
typedef UInt32 AudioChannelLayoutTag;
#define AudioChannelLayoutTag_GetNumberOfChannels(layoutTag) ((UInt32)((layoutTag) & 0x0000FFFF))

enum {
	kAudioChannelLayoutTag_UseChannelDescriptions = (0L << 16) | 0,
	kAudioChannelLayoutTag_UseChannelBitmap = (1L << 16) | 0,
	kAudioChannelLayoutTag_Mono = (100L << 16) | 1,
	kAudioChannelLayoutTag_Stereo = (101L << 16) | 2,
	kAudioChannelLayoutTag_StereoHeadphones = (102L << 16) | 2,
	kAudioChannelLayoutTag_MatrixStereo = (103L << 16) | 2,
	kAudioChannelLayoutTag_MidSide = (104L << 16) | 2,
	kAudioChannelLayoutTag_XY = (105L << 16) | 2,
	kAudioChannelLayoutTag_Binaural = (106L << 16) | 2,
	kAudioChannelLayoutTag_Ambisonic_B_Format = (107L << 16) | 4,
	kAudioChannelLayoutTag_Quadraphonic = (108L << 16) | 4,
	kAudioChannelLayoutTag_Pentagonal = (109L << 16) | 5,
	kAudioChannelLayoutTag_Hexagonal = (110L << 16) | 6,
	kAudioChannelLayoutTag_Octagonal = (111L << 16) | 8,
	kAudioChannelLayoutTag_Cube = (112L << 16) | 8,
	kAudioChannelLayoutTag_MPEG_1_0 = kAudioChannelLayoutTag_Mono,
	kAudioChannelLayoutTag_MPEG_2_0 = kAudioChannelLayoutTag_Stereo,
	kAudioChannelLayoutTag_MPEG_3_0_A = (113L << 16) | 3,
	kAudioChannelLayoutTag_MPEG_3_0_B = (114L << 16) | 3,
	kAudioChannelLayoutTag_MPEG_4_0_A = (115L << 16) | 4,
	kAudioChannelLayoutTag_MPEG_4_0_B = (116L << 16) | 4,
	kAudioChannelLayoutTag_MPEG_5_0_A = (117L << 16) | 5,
	kAudioChannelLayoutTag_MPEG_5_0_B = (118L << 16) | 5,
	kAudioChannelLayoutTag_MPEG_5_0_C = (119L << 16) | 5,
	kAudioChannelLayoutTag_MPEG_5_0_D = (120L << 16) | 5,
	kAudioChannelLayoutTag_MPEG_5_1_A = (121L << 16) | 6,
	kAudioChannelLayoutTag_MPEG_5_1_B = (122L << 16) | 6,
	kAudioChannelLayoutTag_MPEG_5_1_C = (123L << 16) | 6,
	kAudioChannelLayoutTag_MPEG_5_1_D = (124L << 16) | 6,
	kAudioChannelLayoutTag_MPEG_6_1_A = (125L << 16) | 7,
	kAudioChannelLayoutTag_MPEG_7_1_A = (126L << 16) | 8,
	kAudioChannelLayoutTag_MPEG_7_1_B = (127L << 16) | 8,
	kAudioChannelLayoutTag_MPEG_7_1_C = (128L << 16) | 8,
	kAudioChannelLayoutTag_Emagic_Default_7_1 = (129L << 16) | 8,
	kAudioChannelLayoutTag_SMPTE_DTV = (130L << 16) | 8,
	kAudioChannelLayoutTag_ITU_1_0 = kAudioChannelLayoutTag_Mono,
	kAudioChannelLayoutTag_ITU_2_0 = kAudioChannelLayoutTag_Stereo,
	kAudioChannelLayoutTag_ITU_2_1 = (131L << 16) | 3,
	kAudioChannelLayoutTag_ITU_2_2 = (132L << 16) | 4,
	kAudioChannelLayoutTag_ITU_3_0 = kAudioChannelLayoutTag_MPEG_3_0_A,
	kAudioChannelLayoutTag_ITU_3_1 = kAudioChannelLayoutTag_MPEG_4_0_A,
	kAudioChannelLayoutTag_ITU_3_2 = kAudioChannelLayoutTag_MPEG_5_0_A,
	kAudioChannelLayoutTag_ITU_3_2_1 = kAudioChannelLayoutTag_MPEG_5_1_A,
	kAudioChannelLayoutTag_ITU_3_4_1 = kAudioChannelLayoutTag_MPEG_7_1_C,
	kAudioChannelLayoutTag_DVD_0 = kAudioChannelLayoutTag_Mono,
	kAudioChannelLayoutTag_DVD_1 = kAudioChannelLayoutTag_Stereo,
	kAudioChannelLayoutTag_DVD_2 = kAudioChannelLayoutTag_ITU_2_1,
	kAudioChannelLayoutTag_DVD_3 = kAudioChannelLayoutTag_ITU_2_2,
	kAudioChannelLayoutTag_DVD_4 = (133L << 16) | 3,
	kAudioChannelLayoutTag_DVD_5 = (134L << 16) | 4,
	kAudioChannelLayoutTag_DVD_6 = (135L << 16) | 5,
	kAudioChannelLayoutTag_DVD_7 = kAudioChannelLayoutTag_MPEG_3_0_A,
	kAudioChannelLayoutTag_DVD_8 = kAudioChannelLayoutTag_MPEG_4_0_A,
	kAudioChannelLayoutTag_DVD_9 = kAudioChannelLayoutTag_MPEG_5_0_A,
	kAudioChannelLayoutTag_DVD_10 = (136L << 16) | 4,
	kAudioChannelLayoutTag_DVD_11 = (137L << 16) | 5,
	kAudioChannelLayoutTag_DVD_12 = kAudioChannelLayoutTag_MPEG_5_1_A,
	kAudioChannelLayoutTag_DVD_13 = kAudioChannelLayoutTag_DVD_8,
	kAudioChannelLayoutTag_DVD_14 = kAudioChannelLayoutTag_DVD_9,
	kAudioChannelLayoutTag_DVD_15 = kAudioChannelLayoutTag_DVD_10,
	kAudioChannelLayoutTag_DVD_16 = kAudioChannelLayoutTag_DVD_11,
	kAudioChannelLayoutTag_DVD_17 = kAudioChannelLayoutTag_DVD_12,
	kAudioChannelLayoutTag_DVD_18 = (138L << 16) | 5,
	kAudioChannelLayoutTag_DVD_19 = kAudioChannelLayoutTag_MPEG_5_0_B,
	kAudioChannelLayoutTag_DVD_20 = kAudioChannelLayoutTag_MPEG_5_1_B,
	kAudioChannelLayoutTag_AudioUnit_4 = kAudioChannelLayoutTag_Quadraphonic,
	kAudioChannelLayoutTag_AudioUnit_5 = kAudioChannelLayoutTag_Pentagonal,
	kAudioChannelLayoutTag_AudioUnit_6 = kAudioChannelLayoutTag_Hexagonal,
	kAudioChannelLayoutTag_AudioUnit_8 = kAudioChannelLayoutTag_Octagonal,
	kAudioChannelLayoutTag_AudioUnit_5_0 = kAudioChannelLayoutTag_MPEG_5_0_B,
	kAudioChannelLayoutTag_AudioUnit_6_0 = (139L << 16) | 6,
	kAudioChannelLayoutTag_AudioUnit_7_0 = (140L << 16) | 7,
	kAudioChannelLayoutTag_AudioUnit_5_1 = kAudioChannelLayoutTag_MPEG_5_1_A,
	kAudioChannelLayoutTag_AudioUnit_6_1 = kAudioChannelLayoutTag_MPEG_6_1_A,
	kAudioChannelLayoutTag_AudioUnit_7_1 = kAudioChannelLayoutTag_MPEG_7_1_C,
	kAudioChannelLayoutTag_AAC_Quadraphonic = kAudioChannelLayoutTag_Quadraphonic,
	kAudioChannelLayoutTag_AAC_4_0 = kAudioChannelLayoutTag_MPEG_4_0_B,
	kAudioChannelLayoutTag_AAC_5_0 = kAudioChannelLayoutTag_MPEG_5_0_D,
	kAudioChannelLayoutTag_AAC_5_1 = kAudioChannelLayoutTag_MPEG_5_1_D,
	kAudioChannelLayoutTag_AAC_6_0 = (141L << 16) | 6,
	kAudioChannelLayoutTag_AAC_6_1 = (142L << 16) | 7,
	kAudioChannelLayoutTag_AAC_7_0 = (143L << 16) | 7,
	kAudioChannelLayoutTag_AAC_7_1 = kAudioChannelLayoutTag_MPEG_7_1_B,
	kAudioChannelLayoutTag_AAC_Octagonal = (144L << 16) | 8,
	kAudioChannelLayoutTag_TMH_10_2_std = (145L << 16) | 16,
	kAudioChannelLayoutTag_TMH_10_2_full = (146L << 16) | 21,
	kAudioChannelLayoutTag_Unknown = 0xFFFF0000
};

/* The description of one channel. */
typedef struct AudioChannelDescription {
	AudioChannelLabel mChannelLabel;
	UInt32 mChannelFlags;
	Float32 mCoordinates[3];
} AudioChannelDescription;

/*
 * A channel layout: a tag, a bitmap (kAudioChannelLayoutTag_UseChannelBitmap)
 * or a list of channel descriptions
 * (kAudioChannelLayoutTag_UseChannelDescriptions).
 */
typedef struct AudioChannelLayout {
	AudioChannelLayoutTag mChannelLayoutTag;
	UInt32 mChannelBitmap;
	UInt32 mNumberChannelDescriptions;
	AudioChannelDescription mChannelDescriptions[1];
} AudioChannelLayout;

#ifdef __cplusplus
}
#endif

#endif
