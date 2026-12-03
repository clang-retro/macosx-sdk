/*
 * ImageCaptureCore.h: the umbrella header of Image Capture Core (Mac OS
 * X 10.6 and later). It finds cameras and scanners and talks to them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#import <ImageCaptureCore/ICCommonConstants.h>
#import <ImageCaptureCore/ICDeviceBrowser.h>
#import <ImageCaptureCore/ICDevice.h>
#import <ImageCaptureCore/ICCameraDevice.h>
#import <ImageCaptureCore/ICCameraItem.h>
#import <ImageCaptureCore/ICScannerDevice.h>
#import <ImageCaptureCore/ICScannerFunctionalUnits.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <ImageCaptureCore/ICScannerBandData.h>
#endif
