/*
 * PDFPage.h: a page of a PDF document (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#include <ApplicationServices/ApplicationServices.h>

@class PDFAnnotation;
@class PDFDocument;
@class PDFPagePrivateVars;
@class PDFSelection;

/* The boxes of a page. */
typedef int PDFDisplayBox;
enum {
	kPDFDisplayBoxMediaBox = 0,
	kPDFDisplayBoxCropBox = 1,
	kPDFDisplayBoxBleedBox = 2,
	kPDFDisplayBoxTrimBox = 3,
	kPDFDisplayBoxArtBox = 4
};

@interface PDFPage : NSObject <NSCopying>
{
@private
	PDFPagePrivateVars *_pdfPriv;
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initWithImage:(NSImage *)image AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (CGPDFPageRef)pageRef AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (PDFDocument *)document;
- (NSString *)label;

/* Boxes and rotation. */
- (NSRect)boundsForBox:(PDFDisplayBox)box;
- (void)setBounds:(NSRect)bounds forBox:(PDFDisplayBox)box;
- (int)rotation;
- (void)setRotation:(int)angle;

/* Annotations. */
- (NSArray *)annotations;
- (BOOL)displaysAnnotations;
- (void)setDisplaysAnnotations:(BOOL)display;
- (void)addAnnotation:(PDFAnnotation *)annotation;
- (void)removeAnnotation:(PDFAnnotation *)annotation;
- (PDFAnnotation *)annotationAtPoint:(NSPoint)point;

/* Drawing. */
- (void)drawWithBox:(PDFDisplayBox)box;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)transformContextForBox:(PDFDisplayBox)box AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Text and selections. */
- (unsigned)numberOfCharacters;
- (NSString *)string;
- (NSAttributedString *)attributedString;
- (NSRect)characterBoundsAtIndex:(int)index;
- (int)characterIndexAtPoint:(NSPoint)point;
- (PDFSelection *)selectionForRect:(NSRect)rect;
- (PDFSelection *)selectionForWordAtPoint:(NSPoint)point;
- (PDFSelection *)selectionForLineAtPoint:(NSPoint)point;
- (PDFSelection *)selectionFromPoint:(NSPoint)startPoint toPoint:(NSPoint)endPoint;
- (PDFSelection *)selectionForRange:(NSRange)range;

- (NSData *)dataRepresentation;
@end
