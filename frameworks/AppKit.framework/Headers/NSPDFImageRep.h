/*
 * NSPDFImageRep.h: an image representation of PDF data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>

@class NSData;

/* An image from PDF data, one page at a time. */
@interface NSPDFImageRep : NSImageRep {
@private
	void *_retro_NSPDFImageRep_reserved[4];
}
+ (id)imageRepWithData:(NSData *)pdfData;
- (id)initWithData:(NSData *)pdfData;
- (NSData *)PDFRepresentation;
- (NSRect)bounds;
- (void)setCurrentPage:(int)page;
- (int)currentPage;
- (int)pageCount;
@end
