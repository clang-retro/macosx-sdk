/*
 * ABPersonView.h: a view that shows and edits one person of the address
 * book (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <AppKit/AppKit.h>
#import <AddressBook/AddressBook.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The card of a person. */
@interface ABPersonView : NSView {
@private
	void *_retro_ABPersonView_reserved[1];
}
/* Get and set the person that the view shows. */
- (ABPerson *)person;
- (void)setPerson:(ABPerson *)person;
/* Get and set whether the user can edit the card. */
- (BOOL)editing;
- (void)setEditing:(BOOL)editing;
/* Get and set whether the view shows the linked people. */
- (BOOL)shouldShowLinkedPeople;
- (void)setShouldShowLinkedPeople:(BOOL)flag;
@end

#endif
