/*
 * PDFAnnotationChoiceWidget.h: a list or a pop-up menu of a form (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFAnnotationChoiceWidgetPrivateVars;

@interface PDFAnnotationChoiceWidget : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationChoiceWidgetPrivateVars *_pdfPriv2;
}
- (NSString *)stringValue;
- (void)setStringValue:(NSString *)stringValue;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)backgroundColor;
- (NSFont *)font;
- (void)setFont:(NSFont *)font;
- (NSColor *)fontColor;
- (void)setFontColor:(NSColor *)fontColor;
- (NSString *)fieldName;
- (void)setFieldName:(NSString *)fieldName;
- (BOOL)isListChoice;
- (void)setIsListChoice:(BOOL)isListChoice;
- (NSArray *)choices;
- (void)setChoices:(NSArray *)choices;
@end

#endif
