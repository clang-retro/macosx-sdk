/*
 * VTPixelTransferProperties.h: the properties of a pixel transfer session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTPIXELTRANSFERPROPERTIES_H
#define VTPIXELTRANSFERPROPERTIES_H

#include <VideoToolbox/VTBase.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The property keys and their values. */
VT_EXPORT const CFStringRef kVTDownsamplingMode_Average VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTDownsamplingMode_Decimate VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationCleanAperture VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationColorPrimaries VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationICCProfile VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationPixelAspectRatio VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationTransferFunction VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DestinationYCbCrMatrix VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_DownsamplingMode VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPixelTransferPropertyKey_ScalingMode VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTScalingMode_CropSourceToCleanAperture VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTScalingMode_Letterbox VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTScalingMode_Normal VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTScalingMode_Trim VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
