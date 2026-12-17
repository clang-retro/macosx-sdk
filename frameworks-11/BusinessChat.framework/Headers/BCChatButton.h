/*
 * BCChatButton.h: the standard button that starts a Business Chat
 * conversation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Business Chat documentation.
 */
#import <AppKit/AppKit.h>

/* The style of the button. */
enum {
	BCChatButtonStyleLight = 0,
	BCChatButtonStyleDark = 1
};
typedef NSInteger BCChatButtonStyle;

/* A button that starts a Business Chat conversation. */
@interface BCChatButton : NSControl
- (instancetype)initWithStyle:(BCChatButtonStyle)style;
@end
