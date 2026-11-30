/*
 * DOMRange.h: ranges of the Document Object Model (DOM Level 2 Range),
 * Mac OS X 10.4 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Traversal and Range specification.
 */
#import <WebKit/DOMCore.h>

@class DOMDocumentFragment;

/* How compareBoundaryPoints:: compares two ranges. */
enum {
	DOM_START_TO_START = 0,
	DOM_START_TO_END = 1,
	DOM_END_TO_END = 2,
	DOM_END_TO_START = 3
};

@interface DOMRange : DOMObject
- (DOMNode *)startContainer;
- (int)startOffset;
- (DOMNode *)endContainer;
- (int)endOffset;
- (BOOL)collapsed;
- (DOMNode *)commonAncestorContainer;
- (void)setStart:(DOMNode *)refNode :(int)offset;
- (void)setEnd:(DOMNode *)refNode :(int)offset;
- (void)setStartBefore:(DOMNode *)refNode;
- (void)setStartAfter:(DOMNode *)refNode;
- (void)setEndBefore:(DOMNode *)refNode;
- (void)setEndAfter:(DOMNode *)refNode;
- (void)collapse:(BOOL)toStart;
- (void)selectNode:(DOMNode *)refNode;
- (void)selectNodeContents:(DOMNode *)refNode;
- (short)compareBoundaryPoints:(unsigned short)how :(DOMRange *)sourceRange;
- (void)deleteContents;
- (DOMDocumentFragment *)extractContents;
- (DOMDocumentFragment *)cloneContents;
- (void)insertNode:(DOMNode *)newNode;
- (void)surroundContents:(DOMNode *)newParent;
- (DOMRange *)cloneRange;
- (NSString *)toString;
- (void)detach;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setStart:(DOMNode *)refNode offset:(int)offset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setEnd:(DOMNode *)refNode offset:(int)offset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (short)compareBoundaryPoints:(unsigned short)how sourceRange:(DOMRange *)sourceRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMDocumentFragment *)createContextualFragment:(NSString *)html AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)intersectsNode:(DOMNode *)refNode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (short)comparePoint:(DOMNode *)refNode offset:(int)offset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isPointInRange:(DOMNode *)refNode offset:(int)offset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMDocument (DOMDocumentRange)
- (DOMRange *)createRange;
@end
