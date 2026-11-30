/*
 * PDFAnnotationButtonWidget.h: a push button, radio button or check box of a form.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationButtonWidgetPrivateVars;

/* The kinds of buttons. */
typedef int PDFWidgetControlType;
enum {
	kPDFWidgetUnknownControl = -1,
	kPDFWidgetPushButtonControl = 0,
	kPDFWidgetRadioButtonControl = 1,
	kPDFWidgetCheckBoxControl = 2
};

@interface PDFAnnotationButtonWidget : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationButtonWidgetPrivateVars *_pdfPriv2;
}
- (PDFWidgetControlType)controlType;
- (int)state;
- (void)setState:(int)state;
- (BOOL)isHighlighted;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)backgroundColor;
- (BOOL)allowsToggleToOff;
- (void)setAllowsToggleToOff:(BOOL)allowsToggleToOff;
- (NSFont *)font;
- (void)setFont:(NSFont *)font;
- (NSColor *)fontColor;
- (void)setFontColor:(NSColor *)fontColor;
- (NSString *)caption;
- (void)setCaption:(NSString *)caption;
- (NSString *)fieldName;
- (void)setHighlighted:(BOOL)flag;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setControlType:(PDFWidgetControlType)type AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setFieldName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)onStateValue AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setOnStateValue:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
