/*
 * PDFAnnotationCircle.h: an ellipse annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationCirclePrivateVars;

@interface PDFAnnotationCircle : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationCirclePrivateVars *_pdfPriv2;
}
- (NSColor *)interiorColor;
- (void)setInteriorColor:(NSColor *)interiorColor;
@end
