/*
 * NSTokenField.h: a text field that shows its value as tokens (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextField.h>
#import <AppKit/NSTokenFieldCell.h>

/* A field of tokens, such as the addresses of a mail message. */
@interface NSTokenField : NSTextField {
@private
	void *_retro_NSTokenField_reserved[5];
}
- (void)setTokenStyle:(NSTokenStyle)style;
- (NSTokenStyle)tokenStyle;
- (void)setCompletionDelay:(NSTimeInterval)delay;
- (NSTimeInterval)completionDelay;
+ (NSTimeInterval)defaultCompletionDelay;
- (void)setTokenizingCharacterSet:(NSCharacterSet *)characterSet;
- (NSCharacterSet *)tokenizingCharacterSet;
+ (NSCharacterSet *)defaultTokenizingCharacterSet;
@end
