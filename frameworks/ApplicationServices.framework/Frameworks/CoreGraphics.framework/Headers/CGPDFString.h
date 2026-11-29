/*
 * CGPDFString.h: the strings of a PDF document (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFSTRING_H_
#define CGPDFSTRING_H_

#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

CG_EXTERN size_t CGPDFStringGetLength(CGPDFStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN const unsigned char *CGPDFStringGetBytePtr(CGPDFStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CFStringRef CGPDFStringCopyTextString(CGPDFStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CFDateRef CGPDFStringCopyDate(CGPDFStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
