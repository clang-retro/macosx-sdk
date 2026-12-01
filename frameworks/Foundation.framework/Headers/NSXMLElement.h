/*
 * NSXMLElement.h: the elements of an XML tree (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSXMLNode.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSDictionary, NSMutableArray, NSString;

/* An element: a name, attributes, namespaces and children. */
@interface NSXMLElement : NSXMLNode {
@private
	void *_retro_NSXMLElement_reserved[7];
}
- (id)initWithName:(NSString *)name;
- (id)initWithName:(NSString *)name URI:(NSString *)URI;
- (id)initWithName:(NSString *)name stringValue:(NSString *)string;
- (id)initWithXMLString:(NSString *)string error:(NSError **)error;
- (NSArray *)elementsForName:(NSString *)name;
- (NSArray *)elementsForLocalName:(NSString *)localName URI:(NSString *)URI;
- (void)addAttribute:(NSXMLNode *)attribute;
- (void)removeAttributeForName:(NSString *)name;
- (void)setAttributes:(NSArray *)attributes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)setAttributesWithDictionary:(NSDictionary *)attributes;
#else
- (void)setAttributesAsDictionary:(NSDictionary *)attributes;
#endif
- (NSArray *)attributes;
- (NSXMLNode *)attributeForName:(NSString *)name;
- (NSXMLNode *)attributeForLocalName:(NSString *)localName URI:(NSString *)URI;
- (void)addNamespace:(NSXMLNode *)aNamespace;
- (void)removeNamespaceForPrefix:(NSString *)name;
- (void)setNamespaces:(NSArray *)namespaces;
- (NSArray *)namespaces;
- (NSXMLNode *)namespaceForPrefix:(NSString *)name;
- (NSXMLNode *)resolveNamespaceForName:(NSString *)name;
- (NSString *)resolvePrefixForNamespaceURI:(NSString *)namespaceURI;
- (void)insertChild:(NSXMLNode *)child atIndex:(NSUInteger)index;
- (void)insertChildren:(NSArray *)children atIndex:(NSUInteger)index;
- (void)removeChildAtIndex:(NSUInteger)index;
- (void)setChildren:(NSArray *)children;
- (void)addChild:(NSXMLNode *)child;
- (void)replaceChildAtIndex:(NSUInteger)index withNode:(NSXMLNode *)node;
- (void)normalizeAdjacentTextNodesPreservingCDATA:(BOOL)preserve;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The old name of setAttributesWithDictionary:. */
@interface NSXMLElement (NSDeprecated)
- (void)setAttributesAsDictionary:(NSDictionary *)attributes;
@end
#endif

#endif
