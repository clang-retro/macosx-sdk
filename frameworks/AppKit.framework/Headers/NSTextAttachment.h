/*
 * NSTextAttachment.h: files and images in text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSAttributedString.h>
#import <AppKit/NSCell.h>

@class NSTextAttachment, NSEvent, NSFileWrapper, NSImage, NSLayoutManager, NSTextContainer, NSTextView, NSView;

/* The character that holds the place of an attachment in the text. */
enum {
	NSAttachmentCharacter = 0xfffc
};

/* The methods of the cell that draws an attachment. */
@protocol NSTextAttachmentCell <NSObject>
- (void)drawWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (BOOL)wantsToTrackMouse;
- (void)highlight:(BOOL)flag withFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (BOOL)trackMouse:(NSEvent *)theEvent inRect:(NSRect)cellFrame ofView:(NSView *)controlView untilMouseUp:(BOOL)flag;
- (NSSize)cellSize;
- (NSPoint)cellBaselineOffset;
- (void)setAttachment:(NSTextAttachment *)anObject;
- (NSTextAttachment *)attachment;
- (void)drawWithFrame:(NSRect)cellFrame inView:(NSView *)controlView characterIndex:(unsigned)charIndex;
- (void)drawWithFrame:(NSRect)cellFrame inView:(NSView *)controlView characterIndex:(unsigned)charIndex layoutManager:(NSLayoutManager *)layoutManager AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)wantsToTrackMouseForEvent:(NSEvent *)theEvent inRect:(NSRect)cellFrame ofView:(NSView *)controlView atCharacterIndex:(unsigned)charIndex;
- (BOOL)trackMouse:(NSEvent *)theEvent inRect:(NSRect)cellFrame ofView:(NSView *)controlView atCharacterIndex:(unsigned)charIndex untilMouseUp:(BOOL)flag;
- (NSRect)cellFrameForTextContainer:(NSTextContainer *)textContainer proposedLineFragment:(NSRect)lineFrag glyphPosition:(NSPoint)position characterIndex:(unsigned)charIndex;
@end

/* An attachment: a file wrapper and the cell that draws it. */
@interface NSTextAttachment : NSObject <NSCoding> {
@private
	void *_retro_NSTextAttachment_reserved[3];
}
- (id)initWithFileWrapper:(NSFileWrapper *)fileWrapper;
- (void)setFileWrapper:(NSFileWrapper *)fileWrapper;
- (NSFileWrapper *)fileWrapper;
- (id <NSTextAttachmentCell>)attachmentCell;
- (void)setAttachmentCell:(id <NSTextAttachmentCell>)cell;
@end

/* An attributed string of one attachment. */
@interface NSAttributedString (NSAttributedStringAttachmentConveniences)
+ (NSAttributedString *)attributedStringWithAttachment:(NSTextAttachment *)attachment;
@end

/* Change the attachments of a mutable attributed string. */
@interface NSMutableAttributedString (NSMutableAttributedStringAttachmentConveniences)
- (void)updateAttachmentsFromPath:(NSString *)path;
@end

/* The cell that draws an attachment by default: its icon. */
@interface NSTextAttachmentCell : NSCell <NSTextAttachmentCell> {
@private
	void *_retro_NSTextAttachmentCell_reserved[1];
}
@end
