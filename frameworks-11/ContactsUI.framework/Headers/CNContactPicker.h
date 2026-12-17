/*
 * CNContactPicker.h: a popover that lets the user pick a contact or a
 * property of a contact (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts UI documentation.
 */
#import <AppKit/AppKit.h>
#import <Contacts/Contacts.h>

@protocol CNContactPickerDelegate;

/* The contact picker popover. */
@interface CNContactPicker : NSObject
@property (copy) NSArray *displayedKeys;
@property (assign) id <CNContactPickerDelegate> delegate;
- (void)showRelativeToRect:(NSRect)positioningRect ofView:(NSView *)positioningView
		preferredEdge:(NSRectEdge)preferredEdge;
- (void)close;
@end

/* The methods that tell the delegate what the user picked. */
@protocol CNContactPickerDelegate <NSObject>
@optional
- (void)contactPicker:(CNContactPicker *)picker didSelectContact:(CNContact *)contact;
- (void)contactPicker:(CNContactPicker *)picker didSelectContactProperty:(CNContactProperty *)contactProperty;
- (void)contactPickerWillClose:(CNContactPicker *)picker;
- (void)contactPickerDidClose:(CNContactPicker *)picker;
@end
