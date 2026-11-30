/*
 * ABPeoplePickerView.h: the people picker view of Cocoa programs
 * (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <AppKit/AppKit.h>
#import <AddressBook/AddressBook.h>

/* How many values of a person the user can select. */
typedef enum {
	ABNoValueSelection = 0,
	ABSingleValueSelection = 1,
	ABMultipleValueSelection = 2
} ABPeoplePickerSelectionBehavior;

/* A view that shows the groups and people of the address book. */
@interface ABPeoplePickerView : NSView
/* The properties that the view shows. */
- (NSArray *)properties;
- (void)addProperty:(NSString *)property;
- (void)removeProperty:(NSString *)property;
- (void)setColumnTitle:(NSString *)title forProperty:(NSString *)property;
- (NSString *)columnTitleForProperty:(NSString *)property;
- (void)setDisplayedProperty:(NSString *)property;
- (NSString *)displayedProperty;
/* The selection. */
- (void)setValueSelectionBehavior:(ABPeoplePickerSelectionBehavior)behavior;
- (ABPeoplePickerSelectionBehavior)valueSelectionBehavior;
- (void)setAllowsGroupSelection:(BOOL)flag;
- (BOOL)allowsGroupSelection;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (BOOL)allowsMultipleSelection;
- (NSArray *)selectedGroups;
- (NSArray *)selectedRecords;
- (NSArray *)selectedValues;
- (NSArray *)selectedIdentifiersForPerson:(ABPerson *)person;
- (void)selectGroup:(ABGroup *)group byExtendingSelection:(BOOL)extend;
- (void)selectRecord:(ABRecord *)record byExtendingSelection:(BOOL)extend;
- (void)selectIdentifier:(NSString *)identifier forPerson:(ABPerson *)person byExtendingSelection:(BOOL)extend;
- (void)deselectGroup:(ABGroup *)group;
- (void)deselectRecord:(ABRecord *)record;
- (void)deselectIdentifier:(NSString *)identifier forPerson:(ABPerson *)person;
- (void)deselectAll:(id)sender;
- (void)clearSearchField:(id)sender;
/* Actions. */
- (void)setTarget:(id)target;
- (id)target;
- (void)setNameDoubleAction:(SEL)action;
- (SEL)nameDoubleAction;
- (void)setGroupDoubleAction:(SEL)action;
- (SEL)groupDoubleAction;
- (IBAction)editInAddressBook:(id)sender;
- (IBAction)selectInAddressBook:(id)sender;
/* The name under which the view saves its column widths. */
- (void)setAutosaveName:(NSString *)name;
- (NSString *)autosaveName;
@end

/* The notifications of a people picker view. */
extern NSString * const ABPeoplePickerGroupSelectionDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern NSString * const ABPeoplePickerNameSelectionDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern NSString * const ABPeoplePickerValueSelectionDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern NSString * const ABPeoplePickerDisplayedPropertyDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
