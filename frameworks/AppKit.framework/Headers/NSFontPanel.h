/*
 * NSFontPanel.h: the shared panel that lets the user select a font.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSPanel.h>

@class NSFont, NSView;

/* The masks of the elements that the font panel shows (10.3 and
   later). */
enum {
	NSFontPanelFaceModeMask = 1 << 0,
	NSFontPanelSizeModeMask = 1 << 1,
	NSFontPanelCollectionModeMask = 1 << 2,
	NSFontPanelUnderlineEffectModeMask = 1 << 8,
	NSFontPanelStrikethroughEffectModeMask = 1 << 9,
	NSFontPanelTextColorEffectModeMask = 1 << 10,
	NSFontPanelDocumentColorEffectModeMask = 1 << 11,
	NSFontPanelShadowEffectModeMask = 1 << 12,
	NSFontPanelAllEffectsModeMask = 0xFFF00,
	NSFontPanelStandardModesMask = 0xFFFF
};
/* ISO C permits only int values in an enum. */
#define NSFontPanelAllModesMask 0xFFFFFFFFU

/* The tags of the old font panel controls. */
enum {
	NSFPPreviewButton = 131,
	NSFPRevertButton = 130,
	NSFPSetButton = 132,
	NSFPPreviewField = 128,
	NSFPSizeField = 129,
	NSFPSizeTitle = 133,
	NSFPCurrentField = 134
};

/* The font panel of the application. */
@interface NSFontPanel : NSPanel {
@private
	void *_retro_NSFontPanel_reserved[120];
}
+ (NSFontPanel *)sharedFontPanel;
+ (BOOL)sharedFontPanelExists;
- (void)setAccessoryView:(NSView *)aView;
- (NSView *)accessoryView;
- (void)setPanelFont:(NSFont *)fontObj isMultiple:(BOOL)flag;
- (NSFont *)panelConvertFont:(NSFont *)fontObj;
- (BOOL)worksWhenModal;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)flag;
- (void)reloadDefaultFontFamilies AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end

/* The method that the font panel calls to ask which elements to show
   (10.3 and later). */
@interface NSObject (NSFontPanelValidationAdditions)
- (unsigned int)validModesForFontPanel:(NSFontPanel *)fontPanel;
@end
