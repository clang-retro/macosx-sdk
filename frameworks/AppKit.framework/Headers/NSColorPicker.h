/*
 * NSColorPicker.h: the abstract superclass of the color pickers of
 * NSColorPanel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSColorPicking.h>

/* A color picker. A subclass implements NSColorPickingCustom. */
@interface NSColorPicker : NSObject <NSColorPickingDefault> {
@private
	void *_retro_NSColorPicker_reserved[3];
}
- (id)initWithPickerMask:(int)mask colorPanel:(NSColorPanel *)owningColorPanel;
- (NSColorPanel *)colorPanel;
- (NSImage *)provideNewButtonImage;
- (void)insertNewButtonImage:(NSImage *)newButtonImage in:(NSButtonCell *)buttonCell;
- (void)viewSizeChanged:(id)sender;
- (void)attachColorList:(NSColorList *)colorList;
- (void)detachColorList:(NSColorList *)colorList;
- (void)setMode:(int)mode;
- (NSString *)buttonToolTip AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSSize)minContentSize AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
