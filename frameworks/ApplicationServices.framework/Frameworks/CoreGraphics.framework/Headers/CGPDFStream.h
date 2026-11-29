/*
 * CGPDFStream.h: the streams of a PDF document (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPDFSTREAM_H_
#define CGPDFSTREAM_H_

#include <CoreGraphics/CGPDFObject.h>

CG_EXTERN_C_BEGIN

/* The encodings of the data of a stream. */
enum CGPDFDataFormat {
	CGPDFDataFormatRaw,
	CGPDFDataFormatJPEGEncoded,
	CGPDFDataFormatJPEG2000
};
typedef enum CGPDFDataFormat CGPDFDataFormat;

CG_EXTERN CGPDFDictionaryRef CGPDFStreamGetDictionary(CGPDFStreamRef stream) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CFDataRef CGPDFStreamCopyData(CGPDFStreamRef stream, CGPDFDataFormat *format) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
