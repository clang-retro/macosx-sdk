/*
 * AVVideoSettings.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

AVF_EXPORT NSString *const AVVideoAverageBitRateKey;
AVF_EXPORT NSString *const AVVideoCleanApertureHeightKey;
AVF_EXPORT NSString *const AVVideoCleanApertureHorizontalOffsetKey;
AVF_EXPORT NSString *const AVVideoCleanApertureKey;
AVF_EXPORT NSString *const AVVideoCleanApertureVerticalOffsetKey;
AVF_EXPORT NSString *const AVVideoCleanApertureWidthKey;
AVF_EXPORT NSString *const AVVideoCodecAppleProRes422;
AVF_EXPORT NSString *const AVVideoCodecAppleProRes4444;
AVF_EXPORT NSString *const AVVideoCodecH264;
AVF_EXPORT NSString *const AVVideoCodecJPEG;
AVF_EXPORT NSString *const AVVideoCodecKey;
AVF_EXPORT NSString *const AVVideoColorPrimariesKey;
AVF_EXPORT NSString *const AVVideoColorPrimaries_EBU_3213;
AVF_EXPORT NSString *const AVVideoColorPrimaries_ITU_R_709_2;
AVF_EXPORT NSString *const AVVideoColorPrimaries_SMPTE_C;
AVF_EXPORT NSString *const AVVideoColorPropertiesKey;
AVF_EXPORT NSString *const AVVideoCompressionPropertiesKey;
AVF_EXPORT NSString *const AVVideoHeightKey;
AVF_EXPORT NSString *const AVVideoMaxKeyFrameIntervalKey;
AVF_EXPORT NSString *const AVVideoPixelAspectRatioHorizontalSpacingKey;
AVF_EXPORT NSString *const AVVideoPixelAspectRatioKey;
AVF_EXPORT NSString *const AVVideoPixelAspectRatioVerticalSpacingKey;
AVF_EXPORT NSString *const AVVideoQualityKey;
AVF_EXPORT NSString *const AVVideoScalingModeFit;
AVF_EXPORT NSString *const AVVideoScalingModeKey;
AVF_EXPORT NSString *const AVVideoScalingModeResize;
AVF_EXPORT NSString *const AVVideoScalingModeResizeAspect;
AVF_EXPORT NSString *const AVVideoScalingModeResizeAspectFill;
AVF_EXPORT NSString *const AVVideoTransferFunctionKey;
AVF_EXPORT NSString *const AVVideoTransferFunction_ITU_R_709_2;
AVF_EXPORT NSString *const AVVideoTransferFunction_SMPTE_240M_1995;
AVF_EXPORT NSString *const AVVideoWidthKey;
AVF_EXPORT NSString *const AVVideoYCbCrMatrixKey;
AVF_EXPORT NSString *const AVVideoYCbCrMatrix_ITU_R_601_4;
AVF_EXPORT NSString *const AVVideoYCbCrMatrix_ITU_R_709_2;
AVF_EXPORT NSString *const AVVideoYCbCrMatrix_SMPTE_240M_1995;

/* The H.264 profile and level of the compression (10.8 and later). */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
AVF_EXPORT NSString *const AVVideoProfileLevelKey;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Baseline30;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Baseline31;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Baseline41;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Main30;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Main31;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Main32;
AVF_EXPORT NSString *const AVVideoProfileLevelH264Main41;
#endif
