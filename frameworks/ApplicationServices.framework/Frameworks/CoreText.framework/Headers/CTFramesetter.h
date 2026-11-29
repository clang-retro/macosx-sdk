/*
 * CTFramesetter.h: framesetters: make frames from an attributed string.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFRAMESETTER_H_
#define CTFRAMESETTER_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFrame.h>
#include <CoreText/CTTypesetter.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTFramesetter *CTFramesetterRef;

CG_EXTERN CFTypeID CTFramesetterGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFramesetterRef CTFramesetterCreateWithAttributedString(CFAttributedStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFrameRef CTFramesetterCreateFrame(CTFramesetterRef framesetter, CFRange stringRange, CGPathRef path, CFDictionaryRef frameAttributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTTypesetterRef CTFramesetterGetTypesetter(CTFramesetterRef framesetter) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGSize CTFramesetterSuggestFrameSizeWithConstraints(CTFramesetterRef framesetter, CFRange stringRange, CFDictionaryRef frameAttributes, CGSize constraints, CFRange *fitRange) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
