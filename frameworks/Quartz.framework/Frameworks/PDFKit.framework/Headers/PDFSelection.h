/*
 * PDFSelection.h: a selection of text on one or more pages (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <PDFKit/PDFPage.h>

@class PDFDocument;
@class PDFSelectionPrivateVars;

@interface PDFSelection : NSObject <NSCopying>
{
@private
	PDFSelectionPrivateVars *_pdfPriv;
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initWithDocument:(PDFDocument *)document AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (NSArray *)pages;
- (NSColor *)color;
- (void)setColor:(NSColor *)color;
- (NSString *)string;
- (NSAttributedString *)attributedString;
- (NSRect)boundsForPage:(PDFPage *)page;
- (void)addSelection:(PDFSelection *)selection;
- (void)extendSelectionAtEnd:(int)succeed;
- (void)extendSelectionAtStart:(int)precede;
- (void)drawForPage:(PDFPage *)page active:(BOOL)active;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)addSelections:(NSArray *)selections AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)drawForPage:(PDFPage *)page withBox:(PDFDisplayBox)box active:(BOOL)active AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
