/*
 * NSTextFieldCell.h: the cells of text fields.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

@class NSColor;

/* The bezel styles of a text field. */
typedef enum {
	NSTextFieldSquareBezel = 0,
	NSTextFieldRoundedBezel = 1
} NSTextFieldBezelStyle;

/* The cell of a text field: text and its colors. */
@interface NSTextFieldCell : NSActionCell {
@private
	void *_retro_NSTextFieldCell_reserved[3];
}
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setDrawsBackground:(BOOL)flag;
- (BOOL)drawsBackground;
- (void)setTextColor:(NSColor *)color;
- (NSColor *)textColor;
- (NSText *)setUpFieldEditorAttributes:(NSText *)textObj;
- (void)setBezelStyle:(NSTextFieldBezelStyle)style;
- (NSTextFieldBezelStyle)bezelStyle;
- (void)setPlaceholderString:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)placeholderString AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setPlaceholderAttributedString:(NSAttributedString *)string AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSAttributedString *)placeholderAttributedString AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setWantsNotificationForMarkedText:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)allowedInputSourceLocales AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAllowedInputSourceLocales:(NSArray *)localeIdentifiers AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
