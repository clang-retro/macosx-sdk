/*
 * NSColorPicking.h: the protocols of a color picker of NSColorPanel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSButtonCell, NSColor, NSColorList, NSColorPanel, NSImage, NSString, NSView;

/* The messages that NSColorPicker implements for each picker. */
@protocol NSColorPickingDefault
- (id)initWithPickerMask:(int)mask colorPanel:(NSColorPanel *)owningColorPanel;
- (NSImage *)provideNewButtonImage;
- (void)insertNewButtonImage:(NSImage *)newButtonImage in:(NSButtonCell *)buttonCell;
- (void)viewSizeChanged:(id)sender;
- (void)alphaControlAddedOrRemoved:(id)sender;
- (void)attachColorList:(NSColorList *)colorList;
- (void)detachColorList:(NSColorList *)colorList;
- (void)setMode:(int)mode;
- (NSString *)buttonToolTip AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSSize)minContentSize AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end

/* The messages that each color picker implements. */
@protocol NSColorPickingCustom <NSColorPickingDefault>
- (BOOL)supportsMode:(int)mode;
- (int)currentMode;
- (NSView *)provideNewView:(BOOL)initialRequest;
- (void)setColor:(NSColor *)newColor;
@end
