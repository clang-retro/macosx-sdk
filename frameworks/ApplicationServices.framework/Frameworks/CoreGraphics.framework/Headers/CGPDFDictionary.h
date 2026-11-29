/*
 * CGPDFDictionary.h: the dictionaries of a PDF document (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFDICTIONARY_H_
#define CGPDFDICTIONARY_H_

#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

CG_EXTERN size_t CGPDFDictionaryGetCount(CGPDFDictionaryRef dict) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetObject(CGPDFDictionaryRef dict, const char *key, CGPDFObjectRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetBoolean(CGPDFDictionaryRef dict, const char *key, CGPDFBoolean *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetInteger(CGPDFDictionaryRef dict, const char *key, CGPDFInteger *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetNumber(CGPDFDictionaryRef dict, const char *key, CGPDFReal *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetName(CGPDFDictionaryRef dict, const char *key, const char **value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetString(CGPDFDictionaryRef dict, const char *key, CGPDFStringRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetArray(CGPDFDictionaryRef dict, const char *key, CGPDFArrayRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetDictionary(CGPDFDictionaryRef dict, const char *key, CGPDFDictionaryRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPDFDictionaryGetStream(CGPDFDictionaryRef dict, const char *key, CGPDFStreamRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The function that CGPDFDictionaryApplyFunction calls for each entry. */
typedef void (*CGPDFDictionaryApplierFunction)(const char *key, CGPDFObjectRef value, void *info);

CG_EXTERN void CGPDFDictionaryApplyFunction(CGPDFDictionaryRef dict, CGPDFDictionaryApplierFunction function, void *info) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
