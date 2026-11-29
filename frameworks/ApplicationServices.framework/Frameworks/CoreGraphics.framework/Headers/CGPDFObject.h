/*
 * CGPDFObject.h: the objects of a PDF document (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFOBJECT_H_
#define CGPDFOBJECT_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef unsigned char CGPDFBoolean;
typedef long CGPDFInteger;
typedef float CGPDFReal;
typedef union CGPDFObject *CGPDFObjectRef;

/* The opaque types of the PDF interface. They are all here because the
 * PDF headers refer to each other. */
typedef struct CGPDFArray *CGPDFArrayRef;
typedef struct CGPDFDictionary *CGPDFDictionaryRef;
typedef struct CGPDFStream *CGPDFStreamRef;
typedef struct CGPDFString *CGPDFStringRef;
typedef struct CGPDFDocument *CGPDFDocumentRef;
typedef struct CGPDFPage *CGPDFPageRef;
typedef struct CGPDFContentStream *CGPDFContentStreamRef;
typedef struct CGPDFOperatorTable *CGPDFOperatorTableRef;
typedef struct CGPDFScanner *CGPDFScannerRef;

/* The types of a PDF object. */
enum CGPDFObjectType {
	kCGPDFObjectTypeNull = 1,
	kCGPDFObjectTypeBoolean,
	kCGPDFObjectTypeInteger,
	kCGPDFObjectTypeReal,
	kCGPDFObjectTypeName,
	kCGPDFObjectTypeString,
	kCGPDFObjectTypeArray,
	kCGPDFObjectTypeDictionary,
	kCGPDFObjectTypeStream
};
typedef enum CGPDFObjectType CGPDFObjectType;

CG_EXTERN CGPDFObjectType CGPDFObjectGetType(CGPDFObjectRef object) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFObjectGetValue(CGPDFObjectRef object, CGPDFObjectType type, void *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
