/*
 * PDFAnnotation.h: the base class of the annotations of a PDF page (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <PDFKit/PDFPage.h>

@class PDFAction;
@class PDFAnnotationPopup;
@class PDFAnnotationPrivateVars;
@class PDFBorder;
@class PDFPage;

@interface PDFAnnotation : NSObject <NSCopying, NSCoding>
{
@private
	PDFAnnotationPrivateVars *_pdfPriv;
}
- (id)initWithBounds:(NSRect)bounds;
- (PDFPage *)page;
- (NSString *)type;
- (NSRect)bounds;
- (void)setBounds:(NSRect)bounds;
- (BOOL)shouldDisplay;
- (void)setShouldDisplay:(BOOL)shouldDisplay;
- (BOOL)shouldPrint;
- (void)setShouldPrint:(BOOL)shouldPrint;
- (BOOL)hasAppearanceStream;
- (PDFBorder *)border;
- (void)setBorder:(PDFBorder *)border;
- (NSColor *)color;
- (void)setColor:(NSColor *)color;
- (NSString *)contents;
- (void)setContents:(NSString *)contents;
- (NSString *)toolTip;
- (void)drawWithBox:(PDFDisplayBox)box;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSDate *)modificationDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setModificationDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)userName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setUserName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (PDFAnnotationPopup *)popup AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setPopup:(PDFAnnotationPopup *)popup AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (PDFAction *)mouseUpAction AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setMouseUpAction:(PDFAction *)action AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeAllAppearanceStreams AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
