/*
 * PDFAnnotationText.h: a note annotation that shows an icon.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationTextPrivateVars;

/* The icons of a note. */
typedef int PDFTextAnnotationIconType;
enum {
	kPDFTextAnnotationIconComment = 0,
	kPDFTextAnnotationIconKey = 1,
	kPDFTextAnnotationIconNote = 2,
	kPDFTextAnnotationIconHelp = 3,
	kPDFTextAnnotationIconNewParagraph = 4,
	kPDFTextAnnotationIconParagraph = 5,
	kPDFTextAnnotationIconInsert = 6
};

@interface PDFAnnotationText : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationTextPrivateVars *_pdfPriv2;
}
- (PDFTextAnnotationIconType)iconType;
- (void)setIconType:(PDFTextAnnotationIconType)iconType;
@end
