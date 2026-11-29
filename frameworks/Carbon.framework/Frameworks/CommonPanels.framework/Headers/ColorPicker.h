/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CommonPanels/ColorPicker*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __COLORPICKER__
#define __COLORPICKER__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    kMaximumSmallFract = 65535,
};

extern SmallFract Fix2SmallFract(Fixed f) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed SmallFract2Fix(SmallFract s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CMY2RGB(const CMYColor *cColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2CMY(const RGBColor *rColor, CMYColor *cColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSL2RGB(const HSLColor *hColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2HSL(const RGBColor *rColor, HSLColor *hColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSV2RGB(const HSVColor *hColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2HSV(const RGBColor *rColor, HSVColor *hColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetColor(Point where, ConstStr255Param prompt, const RGBColor *inColor, RGBColor *outColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __COLORPICKER__ */
