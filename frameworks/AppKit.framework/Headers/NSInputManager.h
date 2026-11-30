/*
 * NSInputManager.h: input methods and the NSTextInput protocol of the
 * views that take text from them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <Foundation/NSRange.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSAttributedString, NSEvent, NSString;

/* The methods of a view that takes text from input methods. */
@protocol NSTextInput
- (void)insertText:(id)aString;
- (void)doCommandBySelector:(SEL)aSelector;
- (void)setMarkedText:(id)aString selectedRange:(NSRange)selRange;
- (void)unmarkText;
- (BOOL)hasMarkedText;
- (long)conversationIdentifier;
- (NSAttributedString *)attributedSubstringFromRange:(NSRange)theRange;
- (NSRange)markedRange;
- (NSRange)selectedRange;
- (NSRect)firstRectForCharacterRange:(NSRange)theRange;
- (unsigned int)characterIndexForPoint:(NSPoint)thePoint;
- (NSArray *)validAttributesForMarkedText;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The attribute of marked text that gives the range to replace (10.5
   and later). */
APPKIT_EXTERN NSString *NSTextInputReplacementRangeAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The input method of the application. */
@interface NSInputManager : NSObject <NSTextInput> {
@private
	void *_retro_NSInputManager_reserved[15];
}
+ (NSInputManager *)currentInputManager;
- (BOOL)handleMouseEvent:(NSEvent *)theMouseEvent;
- (void)markedTextAbandoned:(id)cli;
- (void)markedTextSelectionChanged:(NSRange)newSel client:(id)cli;
- (BOOL)wantsToInterpretAllKeystrokes;
- (NSString *)localizedInputManagerName;
@end
