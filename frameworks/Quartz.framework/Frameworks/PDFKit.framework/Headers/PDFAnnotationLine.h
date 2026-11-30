/*
 * PDFAnnotationLine.h: a line annotation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAnnotation.h>

@class PDFAnnotationLinePrivateVars;

/* The styles of the ends of a line. */
typedef int PDFLineStyle;
enum {
	kPDFLineStyleNone = 0,
	kPDFLineStyleSquare = 1,
	kPDFLineStyleCircle = 2,
	kPDFLineStyleDiamond = 3,
	kPDFLineStyleOpenArrow = 4,
	kPDFLineStyleClosedArrow = 5
};

@interface PDFAnnotationLine : PDFAnnotation <NSCopying, NSCoding>
{
@private
	PDFAnnotationLinePrivateVars *_pdfPriv2;
}
- (NSPoint)startPoint;
- (void)setStartPoint:(NSPoint)startPoint;
- (NSPoint)endPoint;
- (void)setEndPoint:(NSPoint)endPoint;
- (PDFLineStyle)startLineStyle;
- (void)setStartLineStyle:(PDFLineStyle)startLineStyle;
- (PDFLineStyle)endLineStyle;
- (void)setEndLineStyle:(PDFLineStyle)endLineStyle;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSColor *)interiorColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setInteriorColor:(NSColor *)color AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
