/*
 * AVMediaFormat.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

AVF_EXPORT NSString *const AVFileTypeAIFC;
AVF_EXPORT NSString *const AVFileTypeAIFF;
AVF_EXPORT NSString *const AVFileTypeAMR;
AVF_EXPORT NSString *const AVFileTypeAppleM4A;
AVF_EXPORT NSString *const AVFileTypeAppleM4V;
AVF_EXPORT NSString *const AVFileTypeCoreAudioFormat;
AVF_EXPORT NSString *const AVFileTypeMPEG4;
AVF_EXPORT NSString *const AVFileTypeQuickTimeMovie;
AVF_EXPORT NSString *const AVFileTypeWAVE;
AVF_EXPORT NSString *const AVMediaCharacteristicAudible;
AVF_EXPORT NSString *const AVMediaCharacteristicFrameBased;
AVF_EXPORT NSString *const AVMediaCharacteristicLegible;
AVF_EXPORT NSString *const AVMediaCharacteristicVisual;
AVF_EXPORT NSString *const AVMediaTypeAudio;
AVF_EXPORT NSString *const AVMediaTypeClosedCaption;
AVF_EXPORT NSString *const AVMediaTypeMuxed;
AVF_EXPORT NSString *const AVMediaTypeSubtitle;
AVF_EXPORT NSString *const AVMediaTypeText;
AVF_EXPORT NSString *const AVMediaTypeTimecode;
AVF_EXPORT NSString *const AVMediaTypeTimedMetadata;
AVF_EXPORT NSString *const AVMediaTypeVideo;

/* The media types and characteristics of 10.8. */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
AVF_EXPORT NSString *const AVMediaTypeMetadata;
AVF_EXPORT NSString *const AVMediaCharacteristicIsMainProgramContent;
AVF_EXPORT NSString *const AVMediaCharacteristicIsAuxiliaryContent;
AVF_EXPORT NSString *const AVMediaCharacteristicContainsOnlyForcedSubtitles;
AVF_EXPORT NSString *const AVMediaCharacteristicTranscribesSpokenDialogForAccessibility;
AVF_EXPORT NSString *const AVMediaCharacteristicDescribesMusicAndSoundForAccessibility;
AVF_EXPORT NSString *const AVMediaCharacteristicEasyToRead;
AVF_EXPORT NSString *const AVMediaCharacteristicDescribesVideoForAccessibility;
AVF_EXPORT NSString *const AVFileType3GPP;
#endif
