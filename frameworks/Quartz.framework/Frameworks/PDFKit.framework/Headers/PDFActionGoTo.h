/*
 * PDFActionGoTo.h: an action that goes to a destination in the document.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAction.h>

@class PDFActionGoToPrivateVars;
@class PDFDestination;

@interface PDFActionGoTo : PDFAction <NSCopying>
{
@private
	PDFActionGoToPrivateVars *_pdfPriv2;
}
- (id)initWithDestination:(PDFDestination *)destination;
- (PDFDestination *)destination;
- (void)setDestination:(PDFDestination *)destination;
@end
