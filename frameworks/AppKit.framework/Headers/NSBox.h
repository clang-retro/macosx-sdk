/*
 * NSBox.h: boxes that group other views.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>

@class NSColor, NSFont;

/* Where the title of a box is. */
typedef enum _NSTitlePosition {
	NSNoTitle = 0,
	NSAboveTop = 1,
	NSAtTop = 2,
	NSBelowTop = 3,
	NSAboveBottom = 4,
	NSAtBottom = 5,
	NSBelowBottom = 6
} NSTitlePosition;

/* The kinds of box. */
typedef enum {
	NSBoxPrimary = 0,
	NSBoxSecondary = 1,
	NSBoxSeparator = 2,
	NSBoxOldStyle = 3,
	NSBoxCustom = 4
} NSBoxType;

/* A box: a border, a title and a content view. */
@interface NSBox : NSView {
@private
	void *_retro_NSBox_reserved[14];
}
- (NSBorderType)borderType;
- (NSTitlePosition)titlePosition;
- (void)setBorderType:(NSBorderType)aType;
- (void)setBoxType:(NSBoxType)boxType;
- (NSBoxType)boxType;
- (void)setTitlePosition:(NSTitlePosition)aPosition;
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (NSFont *)titleFont;
- (void)setTitleFont:(NSFont *)fontObj;
- (NSRect)borderRect;
- (NSRect)titleRect;
- (id)titleCell;
- (void)sizeToFit;
- (NSSize)contentViewMargins;
- (void)setContentViewMargins:(NSSize)offsetSize;
- (void)setFrameFromContentFrame:(NSRect)contentFrame;
- (id)contentView;
- (void)setContentView:(NSView *)aView;
- (void)setTitleWithMnemonic:(NSString *)stringWithAmpersand;
- (BOOL)isTransparent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setTransparent:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)borderWidth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setBorderWidth:(float)borderWidth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)cornerRadius AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setCornerRadius:(float)cornerRadius AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSColor *)borderColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setBorderColor:(NSColor *)borderColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSColor *)fillColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setFillColor:(NSColor *)fillColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
