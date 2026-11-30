/*
 * NSXMLDocument.h: an XML document (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSXMLNode.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSData, NSDictionary, NSString, NSURL, NSXMLDTD;

/* The kinds of output that -XMLData writes. */
typedef enum {
	NSXMLDocumentXMLKind = 0,
	NSXMLDocumentXHTMLKind,
	NSXMLDocumentHTMLKind,
	NSXMLDocumentTextKind
} NSXMLDocumentContentKind;

/* An XML document: a root element, a DTD and the document properties. */
@interface NSXMLDocument : NSXMLNode {
@private
	void *_retro_NSXMLDocument_reserved[10];
}
+ (Class)replacementClassForClass:(Class)cls;
- (id)initWithXMLString:(NSString *)string options:(NSUInteger)mask error:(NSError **)error;
- (id)initWithContentsOfURL:(NSURL *)url options:(NSUInteger)mask error:(NSError **)error;
- (id)initWithData:(NSData *)data options:(NSUInteger)mask error:(NSError **)error;
- (id)initWithRootElement:(NSXMLElement *)element;
- (void)setCharacterEncoding:(NSString *)encoding;
- (NSString *)characterEncoding;
- (void)setVersion:(NSString *)version;
- (NSString *)version;
- (void)setStandalone:(BOOL)standalone;
- (BOOL)isStandalone;
- (void)setDocumentContentKind:(NSXMLDocumentContentKind)kind;
- (NSXMLDocumentContentKind)documentContentKind;
- (void)setMIMEType:(NSString *)MIMEType;
- (NSString *)MIMEType;
- (void)setDTD:(NSXMLDTD *)documentTypeDeclaration;
- (NSXMLDTD *)DTD;
- (void)setRootElement:(NSXMLNode *)root;
- (NSXMLElement *)rootElement;
- (void)insertChild:(NSXMLNode *)child atIndex:(NSUInteger)index;
- (void)insertChildren:(NSArray *)children atIndex:(NSUInteger)index;
- (void)removeChildAtIndex:(NSUInteger)index;
- (void)setChildren:(NSArray *)children;
- (void)addChild:(NSXMLNode *)child;
- (void)replaceChildAtIndex:(NSUInteger)index withNode:(NSXMLNode *)node;
- (NSData *)XMLData;
- (NSData *)XMLDataWithOptions:(NSUInteger)options;
- (id)objectByApplyingXSLT:(NSData *)xslt arguments:(NSDictionary *)arguments error:(NSError **)error;
- (id)objectByApplyingXSLTString:(NSString *)xslt arguments:(NSDictionary *)arguments error:(NSError **)error;
- (id)objectByApplyingXSLTAtURL:(NSURL *)xsltURL arguments:(NSDictionary *)argument error:(NSError **)error;
- (BOOL)validateAndReturnError:(NSError **)error;
@end

#endif
