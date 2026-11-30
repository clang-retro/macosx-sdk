/*
 * PDFActionURL.h: an action that opens a URL (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAction.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFActionURLPrivateVars;

@interface PDFActionURL : PDFAction <NSCopying>
{
@private
	PDFActionURLPrivateVars *_pdfPriv2;
}
- (id)initWithURL:(NSURL *)url;
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
@end
#endif
