/*
 * PDFAction.h: the actions of PDF links and outline items.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>

@class PDFActionPrivateVars;

@interface PDFAction : NSObject <NSCopying>
{
@private
	PDFActionPrivateVars *_pdfPriv;
}
- (NSString *)type;
@end
