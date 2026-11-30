/*
 * addressbook.m: use the Objective-C classes of the Address Book, so
 * that the program links against the stubs of AddressBook (Mac OS X
 * 10.2 and later). For 10.3 and later it also uses the people picker
 * view of AddressBookUI.h.
 */
#import <AddressBook/AddressBook.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
#import <AddressBook/AddressBookUI.h>
#endif

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	ABAddressBook *book = [ABAddressBook sharedAddressBook];
	ABSearchElement *search = [ABPerson searchElementForProperty:kABLastNameProperty label:nil key:nil
		value:@"Smith" comparison:kABEqualCaseInsensitive];
	ABMutableMultiValue *mails = [[ABMutableMultiValue alloc] init];
	NSArray *found = [book recordsMatchingSearchElement:search];

	[mails addValue:@"a@example.com" withLabel:kABEmailWorkLabel];
	if ([found count] > 0)
		[[found objectAtIndex:0] valueForProperty:kABFirstNameProperty];
	[mails release];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	[[ABPeoplePickerView alloc] release];
#endif
	[pool release];
	return 0;
}
