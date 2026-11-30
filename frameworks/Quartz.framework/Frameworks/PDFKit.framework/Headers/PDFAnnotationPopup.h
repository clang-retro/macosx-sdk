/*
 * PDFAnnotationPopup.h: the window of a note (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFAnnotationPopupPrivateVars;

@interface PDFAnnotationPopup : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationPopupPrivateVars *_pdfPriv2;
}
- (BOOL)isOpen;
- (void)setIsOpen:(BOOL)isOpen;
@end

#endif
