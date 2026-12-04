/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/QuickdrawText*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __QUICKDRAWTEXT__
#define __QUICKDRAWTEXT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern short PixelToChar(Ptr textBuf, long textLength, Fixed slop, Fixed pixelWidth, Boolean *leadingEdge, Fixed *widthRemaining, JustStyleCode styleRunPosition, Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short CharToPixel(Ptr textBuf, long textLength, Fixed slop, long offset, short direction, JustStyleCode styleRunPosition, Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawJustified(Ptr textPtr, long textLength, Fixed slop, JustStyleCode styleRunPosition, Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MeasureJustified(Ptr textPtr, long textLength, Fixed slop, Ptr charLocs, JustStyleCode styleRunPosition, Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed PortionLine(Ptr textPtr, long textLen, JustStyleCode styleRunPosition, Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HiliteText(Ptr textPtr, short textLength, short firstOffset, short secondOffset, OffsetTable offsets) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long VisibleLength(Ptr textPtr, long textLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short TruncString(short width, Str255 theString, TruncCode truncWhere) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short TruncText(short width, Ptr textPtr, short *length, TruncCode truncWhere) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StyledLineBreakCode StyledLineBreak(Ptr textPtr, long textLen, long textStart, long textEnd, long flags, Fixed *textWidth, long *textOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus StandardGlyphs(void *dataStream, ByteCount size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetFormatOrder(FormatOrderPtr ordering, short firstFormat, short lastFormat, Boolean lineRight, StyleRunDirectionUPP rlDirProc, Ptr dirParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void stdtext(short count, const void *textAddr, const Point *numer, const Point *denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKDRAWTEXT__ */
