/*
 * PDFActionRemoteGoTo.h: an action that goes to a page of another PDF file (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAction.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFActionRemoteGoToPrivateVars;

@interface PDFActionRemoteGoTo : PDFAction <NSCopying>
{
@private
	PDFActionRemoteGoToPrivateVars *_pdfPriv2;
}
- (id)initWithPageIndex:(NSUInteger)pageIndex atPoint:(NSPoint)point fileURL:(NSURL *)url;
- (NSUInteger)pageIndex;
- (void)setPageIndex:(NSUInteger)pageIndex;
- (NSPoint)point;
- (void)setPoint:(NSPoint)point;
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
@end
#endif
