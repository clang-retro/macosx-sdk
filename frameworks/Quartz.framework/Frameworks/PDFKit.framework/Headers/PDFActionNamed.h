/*
 * PDFActionNamed.h: a named action: next page, print, zoom and others.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAction.h>

@class PDFActionNamedPrivateVars;

/* The named actions. */
typedef int PDFActionNamedName;
enum {
	kPDFActionNamedNone = 0,
	kPDFActionNamedNextPage = 1,
	kPDFActionNamedPreviousPage = 2,
	kPDFActionNamedFirstPage = 3,
	kPDFActionNamedLastPage = 4,
	kPDFActionNamedGoBack = 5,
	kPDFActionNamedGoForward = 6,
	kPDFActionNamedGoToPage = 7,
	kPDFActionNamedFind = 8,
	kPDFActionNamedPrint = 9,
	kPDFActionNamedZoomIn = 10,
	kPDFActionNamedZoomOut = 11
};

@interface PDFActionNamed : PDFAction <NSCopying>
{
@private
	PDFActionNamedPrivateVars *_pdfPriv2;
}
- (id)initWithName:(PDFActionNamedName)name;
- (PDFActionNamedName)name;
- (void)setName:(PDFActionNamedName)name;
@end
