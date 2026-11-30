/*
 * PDFAnnotationMarkup.h: a highlight, strike-out or underline annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationMarkupPrivateVars;

/* The kinds of markup. */
typedef int PDFMarkupType;
enum {
	kPDFMarkupTypeHighlight = 0,
	kPDFMarkupTypeStrikeOut = 1,
	kPDFMarkupTypeUnderline = 2
};

@interface PDFAnnotationMarkup : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationMarkupPrivateVars *_pdfPriv2;
}
- (NSArray *)quadrilateralPoints;
- (void)setQuadrilateralPoints:(NSArray *)quadrilateralPoints;
- (PDFMarkupType)markupType;
- (void)setMarkupType:(PDFMarkupType)markupType;
@end
