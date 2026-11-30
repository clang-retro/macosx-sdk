/*
 * PDFAnnotationFreeText.h: an annotation that shows text on the page.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationFreeTextPrivateVars;

@interface PDFAnnotationFreeText : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationFreeTextPrivateVars *_pdfPriv2;
}
- (NSFont *)font;
- (void)setFont:(NSFont *)font;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSColor *)fontColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setFontColor:(NSColor *)color AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSTextAlignment)alignment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAlignment:(NSTextAlignment)alignment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
