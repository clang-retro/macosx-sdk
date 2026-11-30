/*
 * OSAScriptView.h: a text view for the source of scripts (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published OSA Kit documentation.
 */
#import <AppKit/AppKit.h>

@class OSAScriptViewPrivate;

@interface OSAScriptView : NSTextView
{
@private
	OSAScriptViewPrivate *_private;
}
- (NSString *)source;
- (void)setSource:(NSString *)source;
- (BOOL)usesScriptAssistant;
- (void)setUsesScriptAssistant:(BOOL)usesScriptAssistant;
- (BOOL)usesTabs;
- (void)setUsesTabs:(BOOL)usesTabs;
- (unsigned int)tabWidth;
- (void)setTabWidth:(unsigned int)tabWidth;
- (BOOL)wrapsLines;
- (void)setWrapsLines:(BOOL)wrapsLines;
- (BOOL)indentsWrappedLines;
- (void)setIndentsWrappedLines:(BOOL)indentsWrappedLines;
- (unsigned int)indentWidth;
- (void)setIndentWidth:(unsigned int)indentWidth;
@end
