/*
 * DOMTraversal.h: node iterators, tree walkers and node filters of the
 * Document Object Model (DOM Level 2 Traversal).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Traversal and Range specification.
 */
#import <WebKit/DOMCore.h>

/* The results of acceptNode:. */
enum {
	DOM_FILTER_ACCEPT = 1,
	DOM_FILTER_REJECT = 2,
	DOM_FILTER_SKIP = 3
};

/* The bits of whatToShow. */
enum {
	DOM_SHOW_ALL = 0xFFFFFFFF,
	DOM_SHOW_ELEMENT = 0x00000001,
	DOM_SHOW_ATTRIBUTE = 0x00000002,
	DOM_SHOW_TEXT = 0x00000004,
	DOM_SHOW_CDATA_SECTION = 0x00000008,
	DOM_SHOW_ENTITY_REFERENCE = 0x00000010,
	DOM_SHOW_ENTITY = 0x00000020,
	DOM_SHOW_PROCESSING_INSTRUCTION = 0x00000040,
	DOM_SHOW_COMMENT = 0x00000080,
	DOM_SHOW_DOCUMENT = 0x00000100,
	DOM_SHOW_DOCUMENT_TYPE = 0x00000200,
	DOM_SHOW_DOCUMENT_FRAGMENT = 0x00000400,
	DOM_SHOW_NOTATION = 0x00000800
};

/* An object that decides which nodes an iterator or a walker shows. */
@protocol DOMNodeFilter <NSObject>
- (short)acceptNode:(DOMNode *)n;
@end

@interface DOMNodeFilter : DOMObject
- (short)acceptNode:(DOMNode *)n;
@end

@interface DOMNodeIterator : DOMObject {
	void *_retro_DOMNodeIterator_reserved[1];
}
- (DOMNode *)root;
- (unsigned long)whatToShow;
- (id <DOMNodeFilter>)filter;
- (BOOL)expandEntityReferences;
- (DOMNode *)nextNode;
- (DOMNode *)previousNode;
- (void)detach;
@end

@interface DOMTreeWalker : DOMObject {
	void *_retro_DOMTreeWalker_reserved[1];
}
- (DOMNode *)root;
- (unsigned long)whatToShow;
- (id <DOMNodeFilter>)filter;
- (BOOL)expandEntityReferences;
- (DOMNode *)currentNode;
- (void)setCurrentNode:(DOMNode *)currentNode;
- (DOMNode *)parentNode;
- (DOMNode *)firstChild;
- (DOMNode *)lastChild;
- (DOMNode *)previousSibling;
- (DOMNode *)nextSibling;
- (DOMNode *)previousNode;
- (DOMNode *)nextNode;
@end

@interface DOMDocument (DOMDocumentTraversal)
- (DOMNodeIterator *)createNodeIterator:(DOMNode *)root :(unsigned long)whatToShow :(id <DOMNodeFilter>)filter :(BOOL)expandEntityReferences;
- (DOMTreeWalker *)createTreeWalker:(DOMNode *)root :(unsigned long)whatToShow :(id <DOMNodeFilter>)filter :(BOOL)expandEntityReferences;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (DOMNodeIterator *)createNodeIterator:(DOMNode *)root whatToShow:(unsigned)whatToShow filter:(id <DOMNodeFilter>)filter expandEntityReferences:(BOOL)expandEntityReferences AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMTreeWalker *)createTreeWalker:(DOMNode *)root whatToShow:(unsigned)whatToShow filter:(id <DOMNodeFilter>)filter expandEntityReferences:(BOOL)expandEntityReferences AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
