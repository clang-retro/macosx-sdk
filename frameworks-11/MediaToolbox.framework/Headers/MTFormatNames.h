/*
 * MTFormatNames.h: the localized names of media types and subtypes,
 * and the professional video format readers (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Toolbox documentation.
 */
#ifndef MTFormatNames_h
#define MTFormatNames_h

#include <MediaToolbox/MTAudioProcessingTap.h>

MT_EXPORT CFStringRef MTCopyLocalizedNameForMediaType(CMMediaType mediaType);
MT_EXPORT CFStringRef MTCopyLocalizedNameForMediaSubType(CMMediaType mediaType,
		FourCharCode mediaSubType);
MT_EXPORT void MTRegisterProfessionalVideoWorkflowFormatReaders(void);

#endif
