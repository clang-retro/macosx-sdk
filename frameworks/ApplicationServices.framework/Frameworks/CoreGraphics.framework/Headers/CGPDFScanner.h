/*
 * CGPDFScanner.h: parse the content streams of PDF pages (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFSCANNER_H_
#define CGPDFSCANNER_H_

#include <CoreGraphics/CGPDFContentStream.h>
#include <CoreGraphics/CGPDFOperatorTable.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CGPDFScannerRef CGPDFScannerCreate(CGPDFContentStreamRef cs, CGPDFOperatorTableRef table, void *info) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGPDFScannerRelease(CGPDFScannerRef scanner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerScan(CGPDFScannerRef scanner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPDFContentStreamRef CGPDFScannerGetContentStream(CGPDFScannerRef scanner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopObject(CGPDFScannerRef scanner, CGPDFObjectRef *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopBoolean(CGPDFScannerRef scanner, CGPDFBoolean *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopInteger(CGPDFScannerRef scanner, CGPDFInteger *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopNumber(CGPDFScannerRef scanner, CGPDFReal *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopName(CGPDFScannerRef scanner, const char **value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopString(CGPDFScannerRef scanner, CGPDFStringRef *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopArray(CGPDFScannerRef scanner, CGPDFArrayRef *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopDictionary(CGPDFScannerRef scanner, CGPDFDictionaryRef *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPDFScannerPopStream(CGPDFScannerRef scanner, CGPDFStreamRef *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Retain SCANNER and return it. */
CG_EXTERN CGPDFScannerRef CGPDFScannerRetain(CGPDFScannerRef scanner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
