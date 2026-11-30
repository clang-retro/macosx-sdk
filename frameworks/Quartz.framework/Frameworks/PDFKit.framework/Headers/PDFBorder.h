/*
 * PDFBorder.h: the border of a PDF annotation (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>

@class PDFBorderPrivateVars;

/* The styles of a border. */
typedef int PDFBorderStyle;
enum {
	kPDFBorderStyleSolid = 0,
	kPDFBorderStyleDashed = 1,
	kPDFBorderStyleBeveled = 2,
	kPDFBorderStyleInset = 3,
	kPDFBorderStyleUnderline = 4
};

@interface PDFBorder : NSObject <NSCopying, NSCoding>
{
@private
	PDFBorderPrivateVars *_pdfPriv;
}
- (PDFBorderStyle)style;
- (void)setStyle:(PDFBorderStyle)style;
- (float)lineWidth;
- (void)setLineWidth:(float)width;
- (float)horizontalCornerRadius;
- (void)setHorizontalCornerRadius:(float)radius;
- (float)verticalCornerRadius;
- (void)setVerticalCornerRadius:(float)radius;
- (NSArray *)dashPattern;
- (void)setDashPattern:(NSArray *)pattern;
- (NSColor *)color;
- (void)setColor:(NSColor *)color;
- (void)drawInRect:(NSRect)rect;
@end
