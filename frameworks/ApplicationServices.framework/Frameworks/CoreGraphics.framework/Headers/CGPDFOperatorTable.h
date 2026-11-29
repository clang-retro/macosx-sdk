/*
 * CGPDFOperatorTable.h: the operator callbacks of a PDF scanner (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFOPERATORTABLE_H_
#define CGPDFOPERATORTABLE_H_

#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

/* The function that the scanner calls for an operator. */
typedef void (*CGPDFOperatorCallback)(CGPDFScannerRef scanner, void *info);

CG_EXTERN CGPDFOperatorTableRef CGPDFOperatorTableCreate(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGPDFOperatorTableRef CGPDFOperatorTableRetain(CGPDFOperatorTableRef table) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGPDFOperatorTableRelease(CGPDFOperatorTableRef table) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGPDFOperatorTableSetCallback(CGPDFOperatorTableRef table, const char *name, CGPDFOperatorCallback callback) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
