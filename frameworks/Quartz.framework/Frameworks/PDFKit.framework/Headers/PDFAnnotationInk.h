/*
 * PDFAnnotationInk.h: a free-hand drawing annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationInkPrivateVars;

@interface PDFAnnotationInk : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationInkPrivateVars *_pdfPriv2;
}
- (NSArray *)paths;
- (void)addBezierPath:(NSBezierPath *)path;
- (void)removeBezierPath:(NSBezierPath *)path;
@end
