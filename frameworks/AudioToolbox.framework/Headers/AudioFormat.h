/*
 * AudioFormat.h: get information about audio formats and channel layouts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioFormat_h__
#define __AudioFormat_h__

#include <AvailabilityMacros.h>
#include <CoreAudio/CoreAudioTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef UInt32 AudioFormatPropertyID;

/* The panning modes. */
typedef UInt32 AudioPanningMode;
enum {
	kPanningMode_SoundField = 3,
	kPanningMode_VectorBasedPanning = 4
};

/* The input of the panning matrix property. */
typedef struct AudioPanningInfo {
	AudioPanningMode mPanningMode;
	UInt32 mCoordinateFlags;
	Float32 mCoordinates[3];
	Float32 mGainScale;
	const AudioChannelLayout *mOutputChannelMap;
} AudioPanningInfo;

/* The balance and fade types. */
enum {
	kAudioBalanceFadeType_MaxUnityGain = 0,
	kAudioBalanceFadeType_EqualPower = 1
};

/* The input of the balance and fade property. */
typedef struct AudioBalanceFade {
	Float32 mLeftRightBalance;
	Float32 mBackFrontFade;
	UInt32 mType;
	const AudioChannelLayout *mChannelLayout;
} AudioBalanceFade;

/* A format and its magic cookie. */
typedef struct AudioFormatInfo {
	AudioStreamBasicDescription mASBD;
	const void *mMagicCookie;
	UInt32 mMagicCookieSize;
} AudioFormatInfo;

/* A format and its channel layout tag. */
typedef struct AudioFormatListItem {
	AudioStreamBasicDescription mASBD;
	AudioChannelLayoutTag mChannelLayoutTag;
} AudioFormatListItem;

/* The properties of the audio format services. */
enum {
	kAudioFormatProperty_FormatInfo = 'fmti',
	kAudioFormatProperty_FormatName = 'fnam',
	kAudioFormatProperty_EncodeFormatIDs = 'acof',
	kAudioFormatProperty_DecodeFormatIDs = 'acif',
	kAudioFormatProperty_FormatList = 'flst',
	kAudioFormatProperty_ASBDFromESDS = 'essd',
	kAudioFormatProperty_ChannelLayoutFromESDS = 'escl',
	kAudioFormatProperty_OutputFormatList = 'ofls',
	kAudioFormatProperty_Encoders = 'aven',
	kAudioFormatProperty_Decoders = 'avde',
	kAudioFormatProperty_AvailableEncodeSampleRates = 'aesr',
	kAudioFormatProperty_AvailableEncodeBitRates = 'aebr',
	kAudioFormatProperty_AvailableEncodeChannelLayoutTags = 'aecl',
	kAudioFormatProperty_AvailableEncodeNumberChannels = 'avnc',
	kAudioFormatProperty_ASBDFromMPEGPacket = 'admp',
	kAudioFormatProperty_BitmapForLayoutTag = 'bmtg',
	kAudioFormatProperty_MatrixMixMap = 'mmap',
	kAudioFormatProperty_ChannelMap = 'chmp',
	kAudioFormatProperty_NumberOfChannelsForLayout = 'nchm',
	kAudioFormatProperty_ValidateChannelLayout = 'vacl',
	kAudioFormatProperty_ChannelLayoutForTag = 'cmpl',
	kAudioFormatProperty_TagForChannelLayout = 'cmpt',
	kAudioFormatProperty_ChannelLayoutName = 'lonm',
	kAudioFormatProperty_ChannelLayoutSimpleName = 'lsnm',
	kAudioFormatProperty_ChannelLayoutForBitmap = 'cmpb',
	kAudioFormatProperty_ChannelName = 'cnam',
	kAudioFormatProperty_ChannelShortName = 'csnm',
	kAudioFormatProperty_TagsForNumberOfChannels = 'tagc',
	kAudioFormatProperty_PanningMatrix = 'panm',
	kAudioFormatProperty_BalanceFade = 'balf',
	kAudioFormatProperty_ID3TagSize = 'id3s',
	kAudioFormatProperty_ID3TagToDictionary = 'id3d'
};

/* The error codes of the audio format services. */
enum {
	kAudioFormatUnspecifiedError = 'what',
	kAudioFormatUnsupportedPropertyError = 'prop',
	kAudioFormatBadPropertySizeError = '!siz',
	kAudioFormatBadSpecifierSizeError = '!spc',
	kAudioFormatUnsupportedDataFormatError = 'fmt?',
	kAudioFormatUnknownFormatError = '!fmt'
};

extern OSStatus AudioFormatGetPropertyInfo(AudioFormatPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *outPropertyDataSize) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioFormatGetProperty(AudioFormatPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
