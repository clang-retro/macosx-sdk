/*
 * NSColorPanel.h: the shared panel that lets the user select a color.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSPanel.h>
#import <AppKit/NSApplication.h>

@class NSColor, NSColorList, NSView;

/* The modes of the color panel. */
enum {
	NSNoModeColorPanel = -1,
	NSGrayModeColorPanel = 0,
	NSRGBModeColorPanel = 1,
	NSCMYKModeColorPanel = 2,
	NSHSBModeColorPanel = 3,
	NSCustomPaletteModeColorPanel = 4,
	NSColorListModeColorPanel = 5,
	NSWheelModeColorPanel = 6,
	NSCrayonModeColorPanel = 7
};

/* The masks of the modes that the panel shows. */
enum {
	NSColorPanelGrayModeMask = 0x00000001,
	NSColorPanelRGBModeMask = 0x00000002,
	NSColorPanelCMYKModeMask = 0x00000004,
	NSColorPanelHSBModeMask = 0x00000008,
	NSColorPanelCustomPaletteModeMask = 0x00000010,
	NSColorPanelColorListModeMask = 0x00000020,
	NSColorPanelWheelModeMask = 0x00000040,
	NSColorPanelCrayonModeMask = 0x00000080,
	NSColorPanelAllModesMask = 0x0000ffff
};

/* The color panel of the application. */
@interface NSColorPanel : NSPanel {
@private
	void *_retro_NSColorPanel_reserved[30];
}
+ (NSColorPanel *)sharedColorPanel;
+ (BOOL)sharedColorPanelExists;
+ (BOOL)dragColor:(NSColor *)color withEvent:(NSEvent *)theEvent fromView:(NSView *)sourceView;
+ (void)setPickerMask:(int)mask;
+ (void)setPickerMode:(int)mode;
- (void)setAccessoryView:(NSView *)aView;
- (NSView *)accessoryView;
- (void)setContinuous:(BOOL)flag;
- (BOOL)isContinuous;
- (void)setShowsAlpha:(BOOL)flag;
- (BOOL)showsAlpha;
- (void)setMode:(int)mode;
- (int)mode;
- (void)setColor:(NSColor *)color;
- (NSColor *)color;
- (float)alpha;
- (void)setAction:(SEL)aSelector;
- (void)setTarget:(id)anObject;
- (void)attachColorList:(NSColorList *)colorList;
- (void)detachColorList:(NSColorList *)colorList;
@end

/* The method that the application calls on the first responder when
   the color changes. */
@interface NSObject (NSColorPanelResponderMethod)
- (void)changeColor:(id)sender;
@end

APPKIT_EXTERN NSString *NSColorPanelColorDidChangeNotification;
