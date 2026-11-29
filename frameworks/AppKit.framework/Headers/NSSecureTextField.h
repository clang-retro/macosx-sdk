/*
 * NSSecureTextField.h: text fields that hide what the user types.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextField.h>

/* A text field that hides what the user types. */
@interface NSSecureTextField : NSTextField
@end

/* The cell of a secure text field. */
@interface NSSecureTextFieldCell : NSTextFieldCell {
@private
	BOOL _retro_echosBullets;
}
- (void)setEchosBullets:(BOOL)flag;
- (BOOL)echosBullets;
@end
