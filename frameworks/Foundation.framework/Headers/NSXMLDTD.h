/*
 * NSXMLDTD.h: the document type declaration of an XML document (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSXMLNode.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSData, NSMutableDictionary, NSString, NSURL, NSXMLDTDNode;

/* A DTD: its identifiers and its declarations. */
@interface NSXMLDTD : NSXMLNode {
@private
	void *_retro_NSXMLDTD_reserved[11];
}
- (id)initWithContentsOfURL:(NSURL *)url options:(NSUInteger)mask error:(NSError **)error;
- (id)initWithData:(NSData *)data options:(NSUInteger)mask error:(NSError **)error;
- (void)setPublicID:(NSString *)publicID;
- (NSString *)publicID;
- (void)setSystemID:(NSString *)systemID;
- (NSString *)systemID;
- (void)insertChild:(NSXMLNode *)child atIndex:(NSUInteger)index;
- (void)insertChildren:(NSArray *)children atIndex:(NSUInteger)index;
- (void)removeChildAtIndex:(NSUInteger)index;
- (void)setChildren:(NSArray *)children;
- (void)addChild:(NSXMLNode *)child;
- (void)replaceChildAtIndex:(NSUInteger)index withNode:(NSXMLNode *)node;
- (NSXMLDTDNode *)entityDeclarationForName:(NSString *)name;
- (NSXMLDTDNode *)notationDeclarationForName:(NSString *)name;
- (NSXMLDTDNode *)elementDeclarationForName:(NSString *)name;
- (NSXMLDTDNode *)attributeDeclarationForName:(NSString *)name elementName:(NSString *)elementName;
+ (NSXMLDTDNode *)predefinedEntityDeclarationForName:(NSString *)name;
@end

#endif
