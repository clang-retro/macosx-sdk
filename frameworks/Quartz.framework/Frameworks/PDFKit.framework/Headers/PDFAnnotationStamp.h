/*
 * PDFAnnotationStamp.h: a rubber stamp annotation (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFAnnotationStampPrivateVars;

@interface PDFAnnotationStamp : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationStampPrivateVars *_pdfPriv2;
}
- (NSString *)name;
- (void)setName:(NSString *)name;
@end

#endif
