/*
 * DOMViews.h: the views of the Document Object Model (DOM Level 2
 * Views).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Views specification.
 */
#import <WebKit/DOMCore.h>

@interface DOMAbstractView : DOMObject
- (DOMDocument *)document;
@end

@interface DOMDocument (DOMDocumentView)
- (DOMAbstractView *)defaultView;
@end
