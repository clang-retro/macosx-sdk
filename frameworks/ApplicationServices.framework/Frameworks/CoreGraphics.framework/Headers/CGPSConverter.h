/*
 * CGPSConverter.h: conversion of PostScript to PDF (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPSCONVERTER_H_
#define CGPSCONVERTER_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGDataConsumer.h>
#include <CoreGraphics/CGDataProvider.h>

CG_EXTERN_C_BEGIN

typedef struct CGPSConverter *CGPSConverterRef;

typedef void (*CGPSConverterBeginDocumentCallback)(void *info);
typedef void (*CGPSConverterEndDocumentCallback)(void *info, bool success);
typedef void (*CGPSConverterBeginPageCallback)(void *info, size_t pageNumber, CFDictionaryRef pageInfo);
typedef void (*CGPSConverterEndPageCallback)(void *info, size_t pageNumber, CFDictionaryRef pageInfo);
typedef void (*CGPSConverterProgressCallback)(void *info);
typedef void (*CGPSConverterMessageCallback)(void *info, CFStringRef message);
typedef void (*CGPSConverterReleaseInfoCallback)(void *info);

/* The callbacks of a converter. VERSION is 0. */
struct CGPSConverterCallbacks {
	unsigned int version;
	CGPSConverterBeginDocumentCallback beginDocument;
	CGPSConverterEndDocumentCallback endDocument;
	CGPSConverterBeginPageCallback beginPage;
	CGPSConverterEndPageCallback endPage;
	CGPSConverterProgressCallback noteProgress;
	CGPSConverterMessageCallback noteMessage;
	CGPSConverterReleaseInfoCallback releaseInfo;
};
typedef struct CGPSConverterCallbacks CGPSConverterCallbacks;

CG_EXTERN CGPSConverterRef CGPSConverterCreate(void *info, const CGPSConverterCallbacks *callbacks, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPSConverterConvert(CGPSConverterRef converter, CGDataProviderRef provider, CGDataConsumerRef consumer, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPSConverterAbort(CGPSConverterRef converter) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN bool CGPSConverterIsConverting(CGPSConverterRef converter) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CFTypeID CGPSConverterGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
