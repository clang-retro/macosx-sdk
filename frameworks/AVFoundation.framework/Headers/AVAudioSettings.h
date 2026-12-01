/*
 * AVAudioSettings.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

enum {
	AVAudioQualityMin = 0,
	AVAudioQualityLow = 32,
	AVAudioQualityMedium = 64,
	AVAudioQualityHigh = 96,
	AVAudioQualityMax = 127
};
typedef NSInteger AVAudioQuality;

AVF_EXPORT NSString *const AVChannelLayoutKey;
AVF_EXPORT NSString *const AVEncoderAudioQualityKey;
AVF_EXPORT NSString *const AVEncoderBitDepthHintKey;
AVF_EXPORT NSString *const AVEncoderBitRateKey;
AVF_EXPORT NSString *const AVEncoderBitRatePerChannelKey;
AVF_EXPORT NSString *const AVFormatIDKey;
AVF_EXPORT NSString *const AVLinearPCMBitDepthKey;
AVF_EXPORT NSString *const AVLinearPCMIsBigEndianKey;
AVF_EXPORT NSString *const AVLinearPCMIsFloatKey;
AVF_EXPORT NSString *const AVLinearPCMIsNonInterleaved;
AVF_EXPORT NSString *const AVNumberOfChannelsKey;
AVF_EXPORT NSString *const AVSampleRateConverterAudioQualityKey;
AVF_EXPORT NSString *const AVSampleRateKey;

/* The old name of AVLinearPCMIsNonInterleaved. */
#define AVLinearPCMIsNonInterleavedKey AVLinearPCMIsNonInterleaved
