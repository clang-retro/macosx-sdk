/*
 * NSFormCell.h: the cells of a form, a title and a text field.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

@class NSAttributedString, NSFont;

/* A cell with a title and an editable text field. */
@interface NSFormCell : NSActionCell {
@private
	void *_retro_NSFormCell_reserved[3];
}
- (id)initTextCell:(NSString *)aString;
- (float)titleWidth:(NSSize)aSize;
- (float)titleWidth;
- (void)setTitleWidth:(float)width;
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (NSFont *)titleFont;
- (void)setTitleFont:(NSFont *)fontObj;
- (BOOL)isOpaque;
- (NSString *)placeholderString AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setPlaceholderString:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSAttributedString *)placeholderAttributedString AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setPlaceholderAttributedString:(NSAttributedString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSTextAlignment)titleAlignment;
- (void)setTitleAlignment:(NSTextAlignment)mode;
- (NSWritingDirection)titleBaseWritingDirection AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTitleBaseWritingDirection:(NSWritingDirection)writingDirection AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTitleWithMnemonic:(NSString *)stringWithAmpersand;
- (NSAttributedString *)attributedTitle;
- (void)setAttributedTitle:(NSAttributedString *)obj;
@end
