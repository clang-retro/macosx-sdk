/*
 * PDFAnnotationSquare.h: a rectangle annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationSquarePrivateVars;

@interface PDFAnnotationSquare : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationSquarePrivateVars *_pdfPriv2;
}
- (NSColor *)interiorColor;
- (void)setInteriorColor:(NSColor *)interiorColor;
@end
