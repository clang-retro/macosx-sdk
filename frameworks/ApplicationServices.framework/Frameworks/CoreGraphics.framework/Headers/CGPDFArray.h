/*
 * CGPDFArray.h: the arrays of a PDF document (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFARRAY_H_
#define CGPDFARRAY_H_

#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

CG_EXTERN size_t CGPDFArrayGetCount(CGPDFArrayRef array) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetObject(CGPDFArrayRef array, size_t index, CGPDFObjectRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetNull(CGPDFArrayRef array, size_t index) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetBoolean(CGPDFArrayRef array, size_t index, CGPDFBoolean *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetInteger(CGPDFArrayRef array, size_t index, CGPDFInteger *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetNumber(CGPDFArrayRef array, size_t index, CGPDFReal *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetName(CGPDFArrayRef array, size_t index, const char **value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetString(CGPDFArrayRef array, size_t index, CGPDFStringRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetArray(CGPDFArrayRef array, size_t index, CGPDFArrayRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetDictionary(CGPDFArrayRef array, size_t index, CGPDFDictionaryRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFArrayGetStream(CGPDFArrayRef array, size_t index, CGPDFStreamRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
