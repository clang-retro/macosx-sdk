/*
 * DOMStylesheets.h: style sheets and media lists of the Document Object
 * Model (DOM Level 2 Style Sheets).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Style specification.
 */
#import <WebKit/DOMCore.h>

@class DOMMediaList;

@interface DOMStyleSheet : DOMObject
- (NSString *)type;
- (BOOL)disabled;
- (void)setDisabled:(BOOL)disabled;
- (DOMNode *)ownerNode;
- (DOMStyleSheet *)parentStyleSheet;
- (NSString *)href;
- (NSString *)title;
- (DOMMediaList *)media;
@end

@interface DOMStyleSheetList : DOMObject
- (unsigned long)length;
- (DOMStyleSheet *)item:(unsigned long)index;
@end

@interface DOMMediaList : DOMObject
- (NSString *)mediaText;
- (void)setMediaText:(NSString *)mediaText;
- (unsigned long)length;
- (NSString *)item:(unsigned long)index;
- (void)deleteMedium:(NSString *)oldMedium;
- (void)appendMedium:(NSString *)newMedium;
@end

@interface DOMDocument (DOMDocumentStyle)
- (DOMStyleSheetList *)styleSheets;
@end
