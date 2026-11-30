/*
 * PDFAnnotationTextWidget.h: a text field of a form.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationTextWidgetPrivateVars;

@interface PDFAnnotationTextWidget : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationTextWidgetPrivateVars *_pdfPriv2;
}
- (NSString *)stringValue;
- (void)setStringValue:(NSString *)stringValue;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)backgroundColor;
- (int)rotation;
- (void)setRotation:(int)rotation;
- (NSFont *)font;
- (void)setFont:(NSFont *)font;
- (NSColor *)fontColor;
- (void)setFontColor:(NSColor *)fontColor;
- (NSTextAlignment)alignment;
- (void)setAlignment:(NSTextAlignment)alignment;
- (NSUInteger)maximumLength;
- (void)setMaximumLength:(NSUInteger)maximumLength;
- (NSString *)fieldName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setFieldName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
