/*
 * VTVideoEncoderList.h: the list of the video encoders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTVIDEOENCODERLIST_H
#define VTVIDEOENCODERLIST_H

#include <VideoToolbox/VTBase.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the video encoders, an array of dictionaries. */
VT_EXPORT OSStatus VTCopyVideoEncoderList(CFDictionaryRef options, CFArrayRef *listOfVideoEncodersOut) VT_AVAILABLE_10_8;

/* The keys of a dictionary of the list. */
VT_EXPORT const CFStringRef kVTVideoEncoderList_CodecName VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTVideoEncoderList_CodecType VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTVideoEncoderList_DisplayName VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTVideoEncoderList_EncoderID VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTVideoEncoderList_EncoderName VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
