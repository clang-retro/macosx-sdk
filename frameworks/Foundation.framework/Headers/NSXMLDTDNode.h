/*
 * NSXMLDTDNode.h: the declarations of a DTD (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSXMLNode.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSString;

/* The kinds of DTD declaration. */
typedef enum {
	NSXMLEntityGeneralKind = 1,
	NSXMLEntityParsedKind,
	NSXMLEntityUnparsedKind,
	NSXMLEntityParameterKind,
	NSXMLEntityPredefined,
	NSXMLAttributeCDATAKind,
	NSXMLAttributeIDKind,
	NSXMLAttributeIDRefKind,
	NSXMLAttributeIDRefsKind,
	NSXMLAttributeEntityKind,
	NSXMLAttributeEntitiesKind,
	NSXMLAttributeNMTokenKind,
	NSXMLAttributeNMTokensKind,
	NSXMLAttributeEnumerationKind,
	NSXMLAttributeNotationKind,
	NSXMLElementDeclarationUndefinedKind,
	NSXMLElementDeclarationEmptyKind,
	NSXMLElementDeclarationAnyKind,
	NSXMLElementDeclarationMixedKind,
	NSXMLElementDeclarationElementKind
} NSXMLDTDNodeKind;

/* A declaration of an element, an attribute, an entity or a notation. */
@interface NSXMLDTDNode : NSXMLNode {
@private
	void *_retro_NSXMLDTDNode_reserved[5];
}
- (id)initWithXMLString:(NSString *)string;
- (void)setDTDKind:(NSXMLDTDNodeKind)kind;
- (NSXMLDTDNodeKind)DTDKind;
- (BOOL)isExternal;
- (void)setPublicID:(NSString *)publicID;
- (NSString *)publicID;
- (void)setSystemID:(NSString *)systemID;
- (NSString *)systemID;
- (void)setNotationName:(NSString *)notationName;
- (NSString *)notationName;
@end

#endif
