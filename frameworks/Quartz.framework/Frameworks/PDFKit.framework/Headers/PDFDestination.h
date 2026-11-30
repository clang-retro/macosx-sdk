/*
 * PDFDestination.h: a point on a page of a PDF document (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#include <float.h>

@class PDFDestinationPrivateVars;
@class PDFPage;

/* A coordinate that the destination does not give. */
#define kPDFDestinationUnspecifiedValue FLT_MAX

@interface PDFDestination : NSObject
{
@private
	PDFDestinationPrivateVars *_pdfPriv;
}
- (id)initWithPage:(PDFPage *)page atPoint:(NSPoint)point;
- (PDFPage *)page;
- (NSPoint)point;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSComparisonResult)compare:(PDFDestination *)destination AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
