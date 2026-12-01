/*
 * NSXMLNodeOptions.h: the options of the XML tree classes (10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObjCRuntime.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

/* The options to make, read and write XML nodes and documents. */
enum {
	NSXMLNodeOptionsNone = 0,
	NSXMLNodeIsCDATA = 1 << 0,
	NSXMLNodeExpandEmptyElement = 1 << 1,
	NSXMLNodeCompactEmptyElement = 1 << 2,
	NSXMLNodeUseSingleQuotes = 1 << 3,
	NSXMLNodeUseDoubleQuotes = 1 << 4,
	NSXMLDocumentTidyHTML = 1 << 9,
	NSXMLDocumentTidyXML = 1 << 10,
	NSXMLDocumentValidate = 1 << 13,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	NSXMLNodeLoadExternalEntitiesAlways = 1 << 14,
	NSXMLNodeLoadExternalEntitiesSameOriginOnly = 1 << 15,
	NSXMLNodeLoadExternalEntitiesNever = 1 << 19,
#endif
	NSXMLDocumentXInclude = 1 << 16,
	NSXMLNodePrettyPrint = 1 << 17,
	NSXMLDocumentIncludeContentTypeDeclaration = 1 << 18,
	NSXMLNodePreserveNamespaceOrder = 1 << 20,
	NSXMLNodePreserveAttributeOrder = 1 << 21,
	NSXMLNodePreserveEntities = 1 << 22,
	NSXMLNodePreservePrefixes = 1 << 23,
	NSXMLNodePreserveCDATA = 1 << 24,
	NSXMLNodePreserveWhitespace = 1 << 25,
	NSXMLNodePreserveDTD = 1 << 26,
	NSXMLNodePreserveCharacterReferences = 1 << 27,
	NSXMLNodePreserveEmptyElements = (NSXMLNodeExpandEmptyElement | NSXMLNodeCompactEmptyElement),
	NSXMLNodePreserveQuotes = (NSXMLNodeUseSingleQuotes | NSXMLNodeUseDoubleQuotes)
};

/* All of the preserve options. From 10.5 it is an enum value, as the
   compilers of 10.5 permit unsigned values in an enum. Before 10.5 it is a
   macro, because ISO C permits only int values in an enum. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
enum {
	NSXMLNodePreserveAll = (NSXMLNodePreserveNamespaceOrder | NSXMLNodePreserveAttributeOrder | NSXMLNodePreserveEntities | NSXMLNodePreservePrefixes | NSXMLNodePreserveCDATA | NSXMLNodePreserveEmptyElements | NSXMLNodePreserveQuotes | NSXMLNodePreserveWhitespace | NSXMLNodePreserveDTD | NSXMLNodePreserveCharacterReferences | 0xFFF00000)
};
#else
#define NSXMLNodePreserveAll 0xFFF0001EU
#endif

#endif
