/*
 * DOMCore.h: the core classes of the Document Object Model (DOM Level 2
 * Core), Mac OS X 10.4 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Core specification.
 *
 * On Mac OS X 10.4 a method with more than one argument has unnamed
 * arguments (insertBefore::). Mac OS X 10.5 adds methods with named
 * arguments (insertBefore:refChild:).
 */
#import <WebKit/DOMObject.h>

@class DOMAttr;
@class DOMCDATASection;
@class DOMComment;
@class DOMDocument;
@class DOMDocumentFragment;
@class DOMDocumentType;
@class DOMElement;
@class DOMEntityReference;
@class DOMImplementation;
@class DOMNamedNodeMap;
@class DOMNodeList;
@class DOMProcessingInstruction;
@class DOMText;

/* The node types. */
enum {
	DOM_ELEMENT_NODE = 1,
	DOM_ATTRIBUTE_NODE = 2,
	DOM_TEXT_NODE = 3,
	DOM_CDATA_SECTION_NODE = 4,
	DOM_ENTITY_REFERENCE_NODE = 5,
	DOM_ENTITY_NODE = 6,
	DOM_PROCESSING_INSTRUCTION_NODE = 7,
	DOM_COMMENT_NODE = 8,
	DOM_DOCUMENT_NODE = 9,
	DOM_DOCUMENT_TYPE_NODE = 10,
	DOM_DOCUMENT_FRAGMENT_NODE = 11,
	DOM_NOTATION_NODE = 12
};

@interface DOMNode : DOMObject
- (NSString *)nodeName;
- (NSString *)nodeValue;
- (void)setNodeValue:(NSString *)nodeValue;
- (unsigned short)nodeType;
- (DOMNode *)parentNode;
- (DOMNodeList *)childNodes;
- (DOMNode *)firstChild;
- (DOMNode *)lastChild;
- (DOMNode *)previousSibling;
- (DOMNode *)nextSibling;
- (DOMNamedNodeMap *)attributes;
- (DOMDocument *)ownerDocument;
- (NSString *)namespaceURI;
- (NSString *)prefix;
- (void)setPrefix:(NSString *)prefix;
- (NSString *)localName;
- (DOMNode *)insertBefore:(DOMNode *)newChild :(DOMNode *)refChild;
- (DOMNode *)replaceChild:(DOMNode *)newChild :(DOMNode *)oldChild;
- (DOMNode *)removeChild:(DOMNode *)oldChild;
- (DOMNode *)appendChild:(DOMNode *)newChild;
- (BOOL)hasChildNodes;
- (DOMNode *)cloneNode:(BOOL)deep;
- (void)normalize;
- (BOOL)isSupported:(NSString *)feature :(NSString *)version;
- (BOOL)hasAttributes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)textContent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setTextContent:(NSString *)textContent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNode *)insertBefore:(DOMNode *)newChild refChild:(DOMNode *)refChild AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNode *)replaceChild:(DOMNode *)newChild oldChild:(DOMNode *)oldChild AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isSupported:(NSString *)feature version:(NSString *)version AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isSameNode:(DOMNode *)other AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isEqualNode:(DOMNode *)other AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)lookupPrefix:(NSString *)namespaceURI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isDefaultNamespace:(NSString *)namespaceURI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)lookupNamespaceURI:(NSString *)prefix AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMNodeList : DOMObject
- (DOMNode *)item:(unsigned long)index;
- (unsigned long)length;
@end

@interface DOMNamedNodeMap : DOMObject
- (DOMNode *)getNamedItem:(NSString *)name;
- (DOMNode *)setNamedItem:(DOMNode *)node;
- (DOMNode *)removeNamedItem:(NSString *)name;
- (DOMNode *)item:(unsigned long)index;
- (unsigned long)length;
- (DOMNode *)getNamedItemNS:(NSString *)namespaceURI :(NSString *)localName;
- (DOMNode *)setNamedItemNS:(DOMNode *)node;
- (DOMNode *)removeNamedItemNS:(NSString *)namespaceURI :(NSString *)localName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (DOMNode *)getNamedItemNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNode *)removeNamedItemNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMImplementation : DOMObject
- (BOOL)hasFeature:(NSString *)feature :(NSString *)version;
- (DOMDocumentType *)createDocumentType:(NSString *)qualifiedName :(NSString *)publicId :(NSString *)systemId;
- (DOMDocument *)createDocument:(NSString *)namespaceURI :(NSString *)qualifiedName :(DOMDocumentType *)doctype;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)hasFeature:(NSString *)feature version:(NSString *)version AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMDocumentType *)createDocumentType:(NSString *)qualifiedName publicId:(NSString *)publicId systemId:(NSString *)systemId AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMDocument *)createDocument:(NSString *)namespaceURI qualifiedName:(NSString *)qualifiedName doctype:(DOMDocumentType *)doctype AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMDocumentFragment : DOMNode
@end

@interface DOMDocument : DOMNode
- (DOMDocumentType *)doctype;
- (DOMImplementation *)implementation;
- (DOMElement *)documentElement;
- (DOMElement *)createElement:(NSString *)tagName;
- (DOMDocumentFragment *)createDocumentFragment;
- (DOMText *)createTextNode:(NSString *)data;
- (DOMComment *)createComment:(NSString *)data;
- (DOMCDATASection *)createCDATASection:(NSString *)data;
- (DOMProcessingInstruction *)createProcessingInstruction:(NSString *)target :(NSString *)data;
- (DOMAttr *)createAttribute:(NSString *)name;
- (DOMEntityReference *)createEntityReference:(NSString *)name;
- (DOMNodeList *)getElementsByTagName:(NSString *)tagname;
- (DOMNode *)importNode:(DOMNode *)importedNode :(BOOL)deep;
- (DOMElement *)createElementNS:(NSString *)namespaceURI :(NSString *)qualifiedName;
- (DOMAttr *)createAttributeNS:(NSString *)namespaceURI :(NSString *)qualifiedName;
- (DOMNodeList *)getElementsByTagNameNS:(NSString *)namespaceURI :(NSString *)localName;
- (DOMElement *)getElementById:(NSString *)elementId;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (DOMProcessingInstruction *)createProcessingInstruction:(NSString *)target data:(NSString *)data AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNode *)importNode:(DOMNode *)importedNode deep:(BOOL)deep AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMElement *)createElementNS:(NSString *)namespaceURI qualifiedName:(NSString *)qualifiedName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMAttr *)createAttributeNS:(NSString *)namespaceURI qualifiedName:(NSString *)qualifiedName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNodeList *)getElementsByTagNameNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNode *)adoptNode:(DOMNode *)source AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)inputEncoding AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)xmlEncoding AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)xmlVersion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setXmlVersion:(NSString *)xmlVersion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)xmlStandalone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setXmlStandalone:(BOOL)xmlStandalone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)documentURI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setDocumentURI:(NSString *)documentURI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMCharacterData : DOMNode
- (NSString *)data;
- (void)setData:(NSString *)data;
- (unsigned long)length;
- (NSString *)substringData:(unsigned long)offset :(unsigned long)length;
- (void)appendData:(NSString *)arg;
- (void)insertData:(unsigned long)offset :(NSString *)arg;
- (void)deleteData:(unsigned long)offset :(unsigned long)length;
- (void)replaceData:(unsigned long)offset :(unsigned long)length :(NSString *)arg;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)substringData:(unsigned)offset length:(unsigned)length AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)insertData:(unsigned)offset data:(NSString *)data AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)deleteData:(unsigned)offset length:(unsigned)length AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)replaceData:(unsigned)offset length:(unsigned)length data:(NSString *)data AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMAttr : DOMNode
- (NSString *)name;
- (BOOL)specified;
- (NSString *)value;
- (void)setValue:(NSString *)value;
- (DOMElement *)ownerElement;
@end

@interface DOMElement : DOMNode
- (NSString *)tagName;
- (NSString *)getAttribute:(NSString *)name;
- (void)setAttribute:(NSString *)name :(NSString *)value;
- (void)removeAttribute:(NSString *)name;
- (DOMAttr *)getAttributeNode:(NSString *)name;
- (DOMAttr *)setAttributeNode:(DOMAttr *)newAttr;
- (DOMAttr *)removeAttributeNode:(DOMAttr *)oldAttr;
- (DOMNodeList *)getElementsByTagName:(NSString *)name;
- (NSString *)getAttributeNS:(NSString *)namespaceURI :(NSString *)localName;
- (void)setAttributeNS:(NSString *)namespaceURI :(NSString *)qualifiedName :(NSString *)value;
- (void)removeAttributeNS:(NSString *)namespaceURI :(NSString *)localName;
- (DOMAttr *)getAttributeNodeNS:(NSString *)namespaceURI :(NSString *)localName;
- (DOMAttr *)setAttributeNodeNS:(DOMAttr *)newAttr;
- (DOMNodeList *)getElementsByTagNameNS:(NSString *)namespaceURI :(NSString *)localName;
- (BOOL)hasAttribute:(NSString *)name;
- (BOOL)hasAttributeNS:(NSString *)namespaceURI :(NSString *)localName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setAttribute:(NSString *)name value:(NSString *)value AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)getAttributeNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAttributeNS:(NSString *)namespaceURI qualifiedName:(NSString *)qualifiedName value:(NSString *)value AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeAttributeNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMAttr *)getAttributeNodeNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMNodeList *)getElementsByTagNameNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasAttributeNS:(NSString *)namespaceURI localName:(NSString *)localName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)offsetLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)offsetTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)offsetWidth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)offsetHeight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMElement *)offsetParent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)clientWidth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)clientHeight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)scrollLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setScrollLeft:(int)scrollLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)scrollTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setScrollTop:(int)scrollTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)scrollWidth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)scrollHeight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)focus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)blur AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)scrollIntoView:(BOOL)alignWithTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)scrollIntoViewIfNeeded:(BOOL)centerIfNeeded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMText : DOMCharacterData
- (DOMText *)splitText:(unsigned long)offset;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)wholeText AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMText *)replaceWholeText:(NSString *)content AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMComment : DOMCharacterData
@end

@interface DOMCDATASection : DOMText
@end

@interface DOMDocumentType : DOMNode
- (NSString *)name;
- (DOMNamedNodeMap *)entities;
- (DOMNamedNodeMap *)notations;
- (NSString *)publicId;
- (NSString *)systemId;
- (NSString *)internalSubset;
@end

@interface DOMNotation : DOMNode
- (NSString *)publicId;
- (NSString *)systemId;
@end

@interface DOMEntity : DOMNode
- (NSString *)publicId;
- (NSString *)systemId;
- (NSString *)notationName;
@end

@interface DOMEntityReference : DOMNode
@end

@interface DOMProcessingInstruction : DOMNode
- (NSString *)target;
- (NSString *)data;
- (void)setData:(NSString *)data;
@end
