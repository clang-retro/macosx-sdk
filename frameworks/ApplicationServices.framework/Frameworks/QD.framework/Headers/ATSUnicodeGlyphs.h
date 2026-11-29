/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeGlyphs*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODEGLYPHS__
#define __ATSUNICODEGLYPHS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSTypes.h>
#include <ATS/SFNTLayoutTypes.h>
#include <QD/ATSUnicodeTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus ATSUGlyphGetIdealMetrics(ATSUStyle iATSUStyle, ItemCount iNumOfGlyphs, GlyphID iGlyphIDs[], ByteOffset iInputOffset, ATSGlyphIdealMetrics oIdealMetrics[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGlyphGetScreenMetrics(ATSUStyle iATSUStyle, ItemCount iNumOfGlyphs, GlyphID iGlyphIDs[], ByteOffset iInputOffset, Boolean iForcingAntiAlias, Boolean iAntiAliasSwitch, ATSGlyphScreenMetrics oScreenMetrics[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetNativeCurveType(ATSUStyle iATSUStyle, ATSCurveType *oCurveType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGlyphGetCubicPaths(ATSUStyle iATSUStyle, GlyphID iGlyphID, ATSCubicMoveToUPP iMoveToProc, ATSCubicLineToUPP iLineToProc, ATSCubicCurveToUPP iCurveToProc, ATSCubicClosePathUPP iClosePathProc, void *iCallbackDataPtr, OSStatus *oCallbackResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGlyphGetQuadraticPaths(ATSUStyle iATSUStyle, GlyphID iGlyphID, ATSQuadraticNewPathUPP iNewPathProc, ATSQuadraticLineUPP iLineProc, ATSQuadraticCurveUPP iCurveProc, ATSQuadraticClosePathUPP iClosePathProc, void *iCallbackDataPtr, OSStatus *oCallbackResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGlyphGetCurvePaths(ATSUStyle iATSUStyle, GlyphID iGlyphID, ByteCount *ioBufferSize, ATSUCurvePaths *oPaths) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetGlyphInfo(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart, UniCharCount iLineLength, ByteCount *ioBufferSize, ATSUGlyphInfoArray *oGlyphInfoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUDrawGlyphInfo(ATSUGlyphInfoArray *iGlyphInfoArray, Float32Point iLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCalculateBaselineDeltas(ATSUStyle iStyle, BslnBaselineClass iBaselineClass, BslnBaselineRecord oBaselineDeltas) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODEGLYPHS__ */
