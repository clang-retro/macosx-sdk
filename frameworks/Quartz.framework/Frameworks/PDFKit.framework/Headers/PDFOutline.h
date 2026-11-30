/*
 * PDFOutline.h: an item of the outline (the table of contents) of a PDF document (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>

@class PDFAction;
@class PDFDestination;
@class PDFDocument;
@class PDFOutlinePrivateVars;

@interface PDFOutline : NSObject
{
@private
	PDFOutlinePrivateVars *_pdfPriv;
}
- (PDFDocument *)document;
- (int)numberOfChildren;
- (PDFOutline *)childAtIndex:(int)index;
- (NSString *)label;
- (PDFDestination *)destination;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)init AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (PDFOutline *)parent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)insertChild:(PDFOutline *)child atIndex:(NSUInteger)index AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeFromParent AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSUInteger)index AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setLabel:(NSString *)label AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isOpen AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setIsOpen:(BOOL)open AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setDestination:(PDFDestination *)destination AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (PDFAction *)action AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAction:(PDFAction *)action AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
