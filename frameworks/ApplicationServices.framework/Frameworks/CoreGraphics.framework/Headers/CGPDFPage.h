/*
 * CGPDFPage.h: the pages of a PDF document.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFPAGE_H_
#define CGPDFPAGE_H_

#include <CoreGraphics/CGAffineTransform.h>
#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

/* The boxes of a page. */
enum CGPDFBox {
	kCGPDFMediaBox = 0,
	kCGPDFCropBox = 1,
	kCGPDFBleedBox = 2,
	kCGPDFTrimBox = 3,
	kCGPDFArtBox = 4
};
typedef enum CGPDFBox CGPDFBox;

CG_EXTERN CGPDFPageRef CGPDFPageRetain(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN void CGPDFPageRelease(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CGPDFDocumentRef CGPDFPageGetDocument(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN size_t CGPDFPageGetPageNumber(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGRect CGPDFPageGetBoxRect(CGPDFPageRef page, CGPDFBox box) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN int CGPDFPageGetRotationAngle(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGAffineTransform CGPDFPageGetDrawingTransform(CGPDFPageRef page, CGPDFBox box, CGRect rect, int rotate, bool preserveAspectRatio) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGPDFDictionaryRef CGPDFPageGetDictionary(CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CFTypeID CGPDFPageGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
