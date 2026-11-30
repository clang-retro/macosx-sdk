/*
 * NSXMLNode.h: the nodes of an XML tree (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSXMLNodeOptions.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSDictionary, NSError, NSString, NSURL;
@class NSXMLElement, NSXMLDocument;

/* The kinds of node. */
typedef enum {
	NSXMLInvalidKind = 0,
	NSXMLDocumentKind,
	NSXMLElementKind,
	NSXMLAttributeKind,
	NSXMLNamespaceKind,
	NSXMLProcessingInstructionKind,
	NSXMLCommentKind,
	NSXMLTextKind,
	NSXMLDTDKind,
	NSXMLEntityDeclarationKind,
	NSXMLAttributeDeclarationKind,
	NSXMLElementDeclarationKind,
	NSXMLNotationDeclarationKind
} NSXMLNodeKind;

/* A node of an XML tree. */
@interface NSXMLNode : NSObject <NSCopying> {
@private
	void *_retro_NSXMLNode_reserved[4];
}
- (id)initWithKind:(NSXMLNodeKind)kind;
- (id)initWithKind:(NSXMLNodeKind)kind options:(NSUInteger)options;
+ (id)document;
+ (id)documentWithRootElement:(NSXMLElement *)element;
+ (id)elementWithName:(NSString *)name;
+ (id)elementWithName:(NSString *)name URI:(NSString *)URI;
+ (id)elementWithName:(NSString *)name stringValue:(NSString *)string;
+ (id)elementWithName:(NSString *)name children:(NSArray *)children attributes:(NSArray *)attributes;
+ (id)attributeWithName:(NSString *)name stringValue:(NSString *)stringValue;
+ (id)attributeWithName:(NSString *)name URI:(NSString *)URI stringValue:(NSString *)stringValue;
+ (id)namespaceWithName:(NSString *)name stringValue:(NSString *)stringValue;
+ (id)processingInstructionWithName:(NSString *)name stringValue:(NSString *)stringValue;
+ (id)commentWithStringValue:(NSString *)stringValue;
+ (id)textWithStringValue:(NSString *)stringValue;
+ (id)DTDNodeWithXMLString:(NSString *)string;
- (NSXMLNodeKind)kind;
- (void)setName:(NSString *)name;
- (NSString *)name;
- (void)setObjectValue:(id)value;
- (id)objectValue;
- (void)setStringValue:(NSString *)string;
- (void)setStringValue:(NSString *)string resolvingEntities:(BOOL)resolve;
- (NSString *)stringValue;
- (NSUInteger)index;
- (NSUInteger)level;
- (NSXMLDocument *)rootDocument;
- (NSXMLNode *)parent;
- (NSUInteger)childCount;
- (NSArray *)children;
- (NSXMLNode *)childAtIndex:(NSUInteger)index;
- (NSXMLNode *)previousSibling;
- (NSXMLNode *)nextSibling;
- (NSXMLNode *)previousNode;
- (NSXMLNode *)nextNode;
- (void)detach;
- (NSString *)XPath;
- (NSString *)localName;
- (NSString *)prefix;
- (void)setURI:(NSString *)URI;
- (NSString *)URI;
+ (NSString *)localNameForName:(NSString *)name;
+ (NSString *)prefixForName:(NSString *)name;
+ (NSXMLNode *)predefinedNamespaceForPrefix:(NSString *)name;
- (NSString *)description;
- (NSString *)XMLString;
- (NSString *)XMLStringWithOptions:(NSUInteger)options;
- (NSString *)canonicalXMLStringPreservingComments:(BOOL)comments;
- (NSArray *)nodesForXPath:(NSString *)xpath error:(NSError **)error;
- (NSArray *)objectsForXQuery:(NSString *)xquery constants:(NSDictionary *)constants error:(NSError **)error;
- (NSArray *)objectsForXQuery:(NSString *)xquery error:(NSError **)error;
@end

#endif
