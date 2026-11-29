/*
 * NSTextStorage.h: the text of the text system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSAttributedString.h>
#import <AppKit/NSAttributedString.h>

@class NSArray, NSFont, NSLayoutManager, NSNotification;

/* What changed in the text storage. */
enum {
	NSTextStorageEditedAttributes = 1,
	NSTextStorageEditedCharacters = 2
};

/* An attributed string that tells its layout managers when it
   changes. */
@interface NSTextStorage : NSMutableAttributedString {
@private
	void *_retro_NSTextStorage_reserved[6];
}
- (void)addLayoutManager:(NSLayoutManager *)obj;
- (void)removeLayoutManager:(NSLayoutManager *)obj;
- (NSArray *)layoutManagers;
- (void)edited:(unsigned)editedMask range:(NSRange)range changeInLength:(int)delta;
- (void)processEditing;
- (void)invalidateAttributesInRange:(NSRange)range;
- (void)ensureAttributesAreFixedInRange:(NSRange)range;
- (BOOL)fixesAttributesLazily;
- (unsigned)editedMask;
- (NSRange)editedRange;
- (int)changeInLength;
- (void)setDelegate:(id)delegate;
- (id)delegate;
@end

/* The methods that the delegate of a text storage can have. */
@interface NSObject (NSTextStorageDelegate)
- (void)textStorageWillProcessEditing:(NSNotification *)notification;
- (void)textStorageDidProcessEditing:(NSNotification *)notification;
@end

APPKIT_EXTERN NSString *NSTextStorageWillProcessEditingNotification;
APPKIT_EXTERN NSString *NSTextStorageDidProcessEditingNotification;
