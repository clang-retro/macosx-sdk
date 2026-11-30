/*
 * WebPreferences.h: the fonts, the text encoding and the other settings
 * of a WebView.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class WebPreferencesPrivate;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* How much a WebView caches (Mac OS X 10.5 and later). */
enum {
	WebCacheModelDocumentViewer = 0,
	WebCacheModelDocumentBrowser = 1,
	WebCacheModelPrimaryWebBrowser = 2
};
typedef unsigned int WebCacheModel;

/* Posted when a preference changes. */
extern NSString *WebPreferencesChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

@interface WebPreferences : NSObject <NSCoding>
{
@private
	WebPreferencesPrivate *_private;
}
+ (WebPreferences *)standardPreferences;
- (id)initWithIdentifier:(NSString *)anIdentifier;
- (NSString *)identifier;

/* Fonts. */
- (NSString *)standardFontFamily;
- (void)setStandardFontFamily:(NSString *)family;
- (NSString *)fixedFontFamily;
- (void)setFixedFontFamily:(NSString *)family;
- (NSString *)serifFontFamily;
- (void)setSerifFontFamily:(NSString *)family;
- (NSString *)sansSerifFontFamily;
- (void)setSansSerifFontFamily:(NSString *)family;
- (NSString *)cursiveFontFamily;
- (void)setCursiveFontFamily:(NSString *)family;
- (NSString *)fantasyFontFamily;
- (void)setFantasyFontFamily:(NSString *)family;
- (int)defaultFontSize;
- (void)setDefaultFontSize:(int)size;
- (int)defaultFixedFontSize;
- (void)setDefaultFixedFontSize:(int)size;
- (int)minimumFontSize;
- (void)setMinimumFontSize:(int)size;
- (int)minimumLogicalFontSize;
- (void)setMinimumLogicalFontSize:(int)size;

/* Text and style sheets. */
- (NSString *)defaultTextEncodingName;
- (void)setDefaultTextEncodingName:(NSString *)encoding;
- (BOOL)userStyleSheetEnabled;
- (void)setUserStyleSheetEnabled:(BOOL)flag;
- (NSURL *)userStyleSheetLocation;
- (void)setUserStyleSheetLocation:(NSURL *)URL;

/* Java, JavaScript and plug-ins. */
- (BOOL)isJavaEnabled;
- (void)setJavaEnabled:(BOOL)flag;
- (BOOL)isJavaScriptEnabled;
- (void)setJavaScriptEnabled:(BOOL)flag;
- (BOOL)javaScriptCanOpenWindowsAutomatically;
- (void)setJavaScriptCanOpenWindowsAutomatically:(BOOL)flag;
- (BOOL)arePlugInsEnabled;
- (void)setPlugInsEnabled:(BOOL)flag;

/* Images. */
- (BOOL)allowsAnimatedImages;
- (void)setAllowsAnimatedImages:(BOOL)flag;
- (BOOL)allowsAnimatedImageLooping;
- (void)setAllowsAnimatedImageLooping:(BOOL)flag;
- (void)setLoadsImagesAutomatically:(BOOL)flag;
- (BOOL)loadsImagesAutomatically;

/* Other settings. */
- (void)setAutosaves:(BOOL)flag;
- (BOOL)autosaves;
- (void)setShouldPrintBackgrounds:(BOOL)flag;
- (BOOL)shouldPrintBackgrounds;
- (void)setPrivateBrowsingEnabled:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)privateBrowsingEnabled AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTabsToLinks:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)tabsToLinks AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setUsesPageCache:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)usesPageCache AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setCacheModel:(WebCacheModel)cacheModel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (WebCacheModel)cacheModel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
