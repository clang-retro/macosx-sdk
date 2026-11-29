/*
 * NSButtonCell.h: the cells of buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

@class NSAttributedString, NSFont, NSImage, NSSound;

/* The kinds of button. */
typedef enum _NSButtonType {
	NSMomentaryLightButton = 0,
	NSPushOnPushOffButton = 1,
	NSToggleButton = 2,
	NSSwitchButton = 3,
	NSRadioButton = 4,
	NSMomentaryChangeButton = 5,
	NSOnOffButton = 6,
	NSMomentaryPushInButton = 7,
	NSMomentaryPushButton = 0,
	NSMomentaryLight = 7
} NSButtonType;

/* The bezel styles of a button. */
typedef enum _NSBezelStyle {
	NSRoundedBezelStyle = 1,
	NSRegularSquareBezelStyle = 2,
	NSThickSquareBezelStyle = 3,
	NSThickerSquareBezelStyle = 4,
	NSDisclosureBezelStyle = 5,
	NSShadowlessSquareBezelStyle = 6,
	NSCircularBezelStyle = 7,
	NSTexturedSquareBezelStyle = 8,
	NSHelpButtonBezelStyle = 9,
	NSSmallSquareBezelStyle = 10,
	NSTexturedRoundedBezelStyle = 11,
	NSRoundRectBezelStyle = 12,
	NSRecessedBezelStyle = 13,
	NSRoundedDisclosureBezelStyle = 14
} NSBezelStyle;

/* The gradient types of a button (10.0 to 10.4). */
typedef enum {
	NSGradientNone = 0,
	NSGradientConcaveWeak = 1,
	NSGradientConcaveStrong = 2,
	NSGradientConvexWeak = 3,
	NSGradientConvexStrong = 4
} NSGradientType;

/* The cell of a button: titles, images, a key equivalent and a sound. */
@interface NSButtonCell : NSActionCell {
@private
	void *_retro_NSButtonCell_reserved[8];
}
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (NSString *)alternateTitle;
- (void)setAlternateTitle:(NSString *)aString;
- (NSImage *)alternateImage;
- (void)setAlternateImage:(NSImage *)image;
- (NSCellImagePosition)imagePosition;
- (void)setImagePosition:(NSCellImagePosition)aPosition;
- (int)highlightsBy;
- (void)setHighlightsBy:(int)aType;
- (int)showsStateBy;
- (void)setShowsStateBy:(int)aType;
- (void)setButtonType:(NSButtonType)aType;
- (BOOL)isOpaque;
- (void)setFont:(NSFont *)fontObj;
- (BOOL)isTransparent;
- (void)setTransparent:(BOOL)flag;
- (void)setPeriodicDelay:(float)delay interval:(float)interval;
- (void)getPeriodicDelay:(float *)delay interval:(float *)interval;
- (NSString *)keyEquivalent;
- (void)setKeyEquivalent:(NSString *)aKeyEquivalent;
- (unsigned int)keyEquivalentModifierMask;
- (void)setKeyEquivalentModifierMask:(unsigned int)mask;
- (NSFont *)keyEquivalentFont;
- (void)setKeyEquivalentFont:(NSFont *)fontObj;
- (void)setKeyEquivalentFont:(NSString *)fontName size:(float)fontSize;
- (void)performClick:(id)sender;
- (void)setTitleWithMnemonic:(NSString *)stringWithAmpersand;
- (void)setAlternateTitleWithMnemonic:(NSString *)stringWithAmpersand;
- (void)setAlternateMnemonicLocation:(unsigned)location;
- (unsigned)alternateMnemonicLocation;
- (NSString *)alternateMnemonic;
- (NSGradientType)gradientType;
- (void)setGradientType:(NSGradientType)type;
- (void)setImageDimsWhenDisabled:(BOOL)flag;
- (BOOL)imageDimsWhenDisabled;
- (void)setShowsBorderOnlyWhileMouseInside:(BOOL)show;
- (BOOL)showsBorderOnlyWhileMouseInside;
- (void)mouseEntered:(NSEvent *)event;
- (void)mouseExited:(NSEvent *)event;
- (NSColor *)backgroundColor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setBackgroundColor:(NSColor *)color AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSAttributedString *)attributedTitle;
- (void)setAttributedTitle:(NSAttributedString *)obj;
- (NSAttributedString *)attributedAlternateTitle;
- (void)setAttributedAlternateTitle:(NSAttributedString *)obj;
- (NSBezelStyle)bezelStyle;
- (void)setBezelStyle:(NSBezelStyle)bezelStyle;
- (void)setSound:(NSSound *)aSound;
- (NSSound *)sound;
- (void)drawImage:(NSImage *)image withFrame:(NSRect)frame inView:(NSView *)controlView AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRect)drawTitle:(NSAttributedString *)title withFrame:(NSRect)frame inView:(NSView *)controlView AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)drawBezelWithFrame:(NSRect)frame inView:(NSView *)controlView AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
