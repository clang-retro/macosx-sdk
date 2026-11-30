/*
 * DRCoreCDText.h: a CD-Text block: the CD-Text of one language for a
 * disc and its tracks (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreCDText
#define _H_DRCoreCDText

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
typedef struct __DRCDTextBlock *DRCDTextBlockRef;

/* The character encodings of CD-Text. */
enum {
	kDRCDTextEncodingISOLatin1Modified = kCFStringEncodingISOLatin1,
	kDRCDTextEncodingASCII = kCFStringEncodingASCII
};

extern CFTypeID DRCDTextBlockGetTypeID(void);
extern DRCDTextBlockRef DRCDTextBlockCreate(CFStringRef language, CFStringEncoding encoding);
/* Make the blocks of the raw CD-Text packs of a disc. */
extern CFArrayRef DRCDTextBlockCreateArrayFromPackList(CFDataRef packs);
extern CFDictionaryRef DRCDTextBlockGetProperties(DRCDTextBlockRef block);
extern void DRCDTextBlockSetProperties(DRCDTextBlockRef block, CFDictionaryRef properties);
extern CFArrayRef DRCDTextBlockGetTrackDictionaries(DRCDTextBlockRef block);
extern void DRCDTextBlockSetTrackDictionaries(DRCDTextBlockRef block, CFArrayRef array);
/* Get and set one value. Track index 0 is the disc. */
extern CFTypeRef DRCDTextBlockGetValue(DRCDTextBlockRef block, CFIndex trackIndex, CFStringRef key);
extern void DRCDTextBlockSetValue(DRCDTextBlockRef block, CFIndex trackIndex, CFStringRef key, CFTypeRef value);
extern UInt8 DRCDTextBlockFlatten(DRCDTextBlockRef block);
#endif

/* The keys of CD-Text. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kDRCDTextArrangerKey;
extern const CFStringRef kDRCDTextCFStringEncodingKey;
extern const CFStringRef kDRCDTextCharacterCodeKey;
extern const CFStringRef kDRCDTextClosedKey;
extern const CFStringRef kDRCDTextComposerKey;
extern const CFStringRef kDRCDTextCopyrightAssertedForNamesKey;
extern const CFStringRef kDRCDTextCopyrightAssertedForSpecialMessagesKey;
extern const CFStringRef kDRCDTextCopyrightAssertedForTitlesKey;
extern const CFStringRef kDRCDTextDiscIdentKey;
extern const CFStringRef kDRCDTextGenreCodeKey;
extern const CFStringRef kDRCDTextGenreKey;
extern const CFStringRef kDRCDTextKey;
extern const CFStringRef kDRCDTextLanguageKey;
extern const CFStringRef kDRCDTextMCNISRCKey;
extern const CFStringRef kDRCDTextPerformerKey;
extern const CFStringRef kDRCDTextSizeKey;
extern const CFStringRef kDRCDTextSongwriterKey;
extern const CFStringRef kDRCDTextSpecialMessageKey;
extern const CFStringRef kDRCDTextTOC2Key;
extern const CFStringRef kDRCDTextTOCKey;
extern const CFStringRef kDRCDTextTitleKey;
#endif

#ifdef __cplusplus
}
#endif

#endif
