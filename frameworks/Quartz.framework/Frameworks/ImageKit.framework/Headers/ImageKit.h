/*
 * ImageKit.h: the umbrella header of Image Kit (Mac OS X 10.5 and
 * later). Image Kit is in the Quartz umbrella framework: include
 * <Quartz/Quartz.h>.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#import <ImageKit/IKImageBrowserView.h>
#import <ImageKit/IKImageView.h>
#import <ImageKit/IKImageEditPanel.h>
#import <ImageKit/IKPictureTaker.h>
#import <ImageKit/IKSaveOptions.h>
#import <ImageKit/IKSlideshow.h>
#import <ImageKit/IKFilterUI.h>
#import <ImageKit/IKFilterUIView.h>
#import <ImageKit/IKFilterBrowserPanel.h>
#import <ImageKit/IKFilterBrowserView.h>
#import <ImageKit/ImageKitDeprecated.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <ImageKit/IKImageBrowserCell.h>
#import <ImageKit/IKCameraDeviceView.h>
#import <ImageKit/IKDeviceBrowserView.h>
#import <ImageKit/IKScannerDeviceView.h>
#endif
