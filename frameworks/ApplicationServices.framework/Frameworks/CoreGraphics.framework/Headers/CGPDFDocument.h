/*
 * CGPDFDocument.h: PDF documents.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFDOCUMENT_H_
#define CGPDFDOCUMENT_H_

#include <CoreGraphics/CGDataProvider.h>
#include <CoreGraphics/CGPDFPage.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CGPDFDocumentRef CGPDFDocumentCreateWithProvider(CGDataProviderRef provider);
CG_EXTERN CGPDFDocumentRef CGPDFDocumentCreateWithURL(CFURLRef url);
CG_EXTERN CGPDFDocumentRef CGPDFDocumentRetain(CGPDFDocumentRef document);
CG_EXTERN void CGPDFDocumentRelease(CGPDFDocumentRef document);
CG_EXTERN void CGPDFDocumentGetVersion(CGPDFDocumentRef document, int *majorVersion, int *minorVersion) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDocumentIsEncrypted(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPDFDocumentUnlockWithPassword(CGPDFDocumentRef document, const char *password) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPDFDocumentIsUnlocked(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPDFDocumentAllowsPrinting(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPDFDocumentAllowsCopying(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGPDFDocumentGetNumberOfPages(CGPDFDocumentRef document);
CG_EXTERN CGPDFPageRef CGPDFDocumentGetPage(CGPDFDocumentRef document, size_t pageNumber) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGPDFDictionaryRef CGPDFDocumentGetCatalog(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGPDFDictionaryRef CGPDFDocumentGetInfo(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPDFArrayRef CGPDFDocumentGetID(CGPDFDocumentRef document) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFTypeID CGPDFDocumentGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* The functions of 10.0 to 10.2 that use page numbers. Use CGPDFPage instead. */
CG_EXTERN CGRect CGPDFDocumentGetMediaBox(CGPDFDocumentRef document, int page);
CG_EXTERN CGRect CGPDFDocumentGetCropBox(CGPDFDocumentRef document, int page);
CG_EXTERN CGRect CGPDFDocumentGetBleedBox(CGPDFDocumentRef document, int page);
CG_EXTERN CGRect CGPDFDocumentGetTrimBox(CGPDFDocumentRef document, int page);
CG_EXTERN CGRect CGPDFDocumentGetArtBox(CGPDFDocumentRef document, int page);
CG_EXTERN int CGPDFDocumentGetRotationAngle(CGPDFDocumentRef document, int page);

CG_EXTERN_C_END

#endif
