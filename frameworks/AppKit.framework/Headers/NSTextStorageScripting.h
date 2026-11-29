/*
 * NSTextStorageScripting.h: the scripting methods of NSTextStorage.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextStorage.h>

@class NSArray, NSColor, NSFont;

/* The parts of the text and its font and color, for scripts. */
@interface NSTextStorage (Scripting)
- (NSArray *)attributeRuns;
- (void)setAttributeRuns:(NSArray *)attributeRuns;
- (NSArray *)paragraphs;
- (void)setParagraphs:(NSArray *)paragraphs;
- (NSArray *)words;
- (void)setWords:(NSArray *)words;
- (NSArray *)characters;
- (void)setCharacters:(NSArray *)characters;
- (NSFont *)font;
- (void)setFont:(NSFont *)font;
- (NSColor *)foregroundColor;
- (void)setForegroundColor:(NSColor *)color;
@end
