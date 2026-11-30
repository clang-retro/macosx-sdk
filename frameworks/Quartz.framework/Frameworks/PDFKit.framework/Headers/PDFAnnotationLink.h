/*
 * PDFAnnotationLink.h: a link annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationLinkPrivateVars;
@class PDFDestination;

@interface PDFAnnotationLink : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationLinkPrivateVars *_pdfPriv2;
}
- (PDFDestination *)destination;
- (void)setDestination:(PDFDestination *)destination;
- (NSURL *)URL;
- (void)setURL:(NSURL *)URL;
@end
