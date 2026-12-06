/*
 * CTFontManager.h: register fonts and get the available fonts. Mac OS X
 * 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONTMANAGER_H_
#define CTFONTMANAGER_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFontDescriptor.h>
#include <CoreText/CTFontManagerErrors.h>
#include <sys/types.h>

CG_EXTERN_C_BEGIN

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the PostScript names of the available fonts. */
CG_EXTERN CFArrayRef CTFontManagerCopyAvailablePostScriptNames(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the family names of the available fonts. */
CG_EXTERN CFArrayRef CTFontManagerCopyAvailableFontFamilyNames(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the URLs of the available font files. */
CG_EXTERN CFArrayRef CTFontManagerCopyAvailableFontURLs(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Compare two font family names (CFStringRef values) for sorting, as the user interface sorts them. */
CG_EXTERN CFComparisonResult CTFontManagerCompareFontFamilyNames(const void *family1, const void *family2, void *context) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the font descriptors of the fonts in the file FILEURL. */
CG_EXTERN CFArrayRef CTFontManagerCreateFontDescriptorsFromURL(CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The scope of a font registration. */
enum {
	kCTFontManagerScopeNone = 0,
	kCTFontManagerScopeProcess = 1,
	kCTFontManagerScopeUser = 2,
	kCTFontManagerScopeSession = 3
};
typedef uint32_t CTFontManagerScope;

/* Register the fonts of FONTURL for SCOPE. On failure, ERROR gets the error. */
CG_EXTERN bool CTFontManagerRegisterFontsForURL(CFURLRef fontURL, CTFontManagerScope scope, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Unregister the fonts of FONTURL for SCOPE. On failure, ERROR gets the error. */
CG_EXTERN bool CTFontManagerUnregisterFontsForURL(CFURLRef fontURL, CTFontManagerScope scope, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Register the fonts of the URLs FONTURLS for SCOPE. On failure, ERRORS gets the errors. */
CG_EXTERN bool CTFontManagerRegisterFontsForURLs(CFArrayRef fontURLs, CTFontManagerScope scope, CFArrayRef *errors) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Unregister the fonts of the URLs FONTURLS for SCOPE. On failure, ERRORS gets the errors. */
CG_EXTERN bool CTFontManagerUnregisterFontsForURLs(CFArrayRef fontURLs, CTFontManagerScope scope, CFArrayRef *errors) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Enable or disable the fonts of the font descriptors DESCRIPTORS. */
CG_EXTERN void CTFontManagerEnableFontDescriptors(CFArrayRef descriptors, bool enable) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the scope in which the fonts of FONTURL are registered. */
CG_EXTERN CTFontManagerScope CTFontManagerGetScopeForURL(CFURLRef fontURL) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return true when the file FONTURL has a font that the system can use. */
CG_EXTERN bool CTFontManagerIsSupportedFont(CFURLRef fontURL) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if defined(__BLOCKS__)
/* Make a run loop source that answers the font requests of other processes with CREATEMATCHESCALLBACK. */
CG_EXTERN CFRunLoopSourceRef CTFontManagerCreateFontRequestRunLoopSource(CFIndex sourceOrder, CFArrayRef (^createMatchesCallback)(CFDictionaryRef requestAttributes, pid_t requestingProcess)) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

/* The key of the bundle identifier in a font request dictionary. */
CG_EXTERN const CFStringRef kCTFontManagerBundleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The settings of the automatic activation of fonts. */
enum {
	kCTFontManagerAutoActivationDefault = 0,
	kCTFontManagerAutoActivationDisabled = 1,
	kCTFontManagerAutoActivationEnabled = 2,
	kCTFontManagerAutoActivationPromptUser = 3
};
typedef uint32_t CTFontManagerAutoActivationSetting;

/* Set the automatic activation setting of the application BUNDLEIDENTIFIER (NULL: the default). */
CG_EXTERN void CTFontManagerSetAutoActivationSetting(CFStringRef bundleIdentifier, CTFontManagerAutoActivationSetting setting) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the automatic activation setting of the application BUNDLEIDENTIFIER (NULL: the default). */
CG_EXTERN CTFontManagerAutoActivationSetting CTFontManagerGetAutoActivationSetting(CFStringRef bundleIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The notification that the font manager sends when the registered fonts change. */
CG_EXTERN const CFStringRef kCTFontManagerRegisteredFontsChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Make a font descriptor from the font data DATA. */
CG_EXTERN CTFontDescriptorRef CTFontManagerCreateFontDescriptorFromData(CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Register or unregister the graphics font FONT for the process. */
CG_EXTERN bool CTFontManagerRegisterGraphicsFont(CGFontRef font, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN bool CTFontManagerUnregisterGraphicsFont(CGFontRef font, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
