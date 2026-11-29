/*
 * CTFontTraits.h: the keys of the font traits dictionary and the symbolic traits.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONTTRAITS_H_
#define CTFONTTRAITS_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

/* The keys of the traits dictionary. */
CG_EXTERN const CFStringRef kCTFontSymbolicTrait AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontWeightTrait AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontWidthTrait AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontSlantTrait AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
	kCTFontClassMaskShift = 28
};

/* The symbolic traits of a font. The top 4 bits are the stylistic class. */
typedef uint32_t CTFontSymbolicTraits;
enum {
	kCTFontItalicTrait = (1U << 0),
	kCTFontBoldTrait = (1U << 1),
	kCTFontExpandedTrait = (1U << 5),
	kCTFontCondensedTrait = (1U << 6),
	kCTFontMonoSpaceTrait = (1U << 10),
	kCTFontVerticalTrait = (1U << 11),
	kCTFontUIOptimizedTrait = (1U << 12)
};
/* This value is larger than an int, so it is a macro. */
#define kCTFontClassMaskTrait ((CTFontSymbolicTraits)(15U << kCTFontClassMaskShift))

/* The stylistic class of a font. The classes from 8 are larger than an
   int, so they are macros. */
typedef uint32_t CTFontStylisticClass;
enum {
	kCTFontUnknownClass = (0 << kCTFontClassMaskShift),
	kCTFontOldStyleSerifsClass = (1 << kCTFontClassMaskShift),
	kCTFontTransitionalSerifsClass = (2 << kCTFontClassMaskShift),
	kCTFontModernSerifsClass = (3 << kCTFontClassMaskShift),
	kCTFontClarendonSerifsClass = (4 << kCTFontClassMaskShift),
	kCTFontSlabSerifsClass = (5 << kCTFontClassMaskShift),
	kCTFontFreeformSerifsClass = (7 << kCTFontClassMaskShift)
};
#define kCTFontSansSerifClass ((CTFontStylisticClass)(8U << kCTFontClassMaskShift))
#define kCTFontOrnamentalsClass ((CTFontStylisticClass)(9U << kCTFontClassMaskShift))
#define kCTFontScriptsClass ((CTFontStylisticClass)(10U << kCTFontClassMaskShift))
#define kCTFontSymbolicClass ((CTFontStylisticClass)(12U << kCTFontClassMaskShift))

CG_EXTERN_C_END

#endif
