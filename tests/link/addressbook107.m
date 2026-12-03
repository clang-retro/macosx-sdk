/*
 * addressbook107.m: use the AddressBook interfaces of Mac OS X 10.6 and
 * 10.7 (the new labels, properties and keys and the person view), so
 * that the program links against the stubs of AddressBook.
 */
#import <AddressBook/AddressBook.h>
#import <AddressBook/AddressBookUI.h>

/* Read the new constants and make a person view. */
int main(void)
{
	NSString *labels[] = { kABPhoneiPhoneLabel };

	(void)labels;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		NSString *keys[] = {
			kABBirthdayComponentsProperty, kABOtherDateComponentsProperty,
			kABInstantMessageProperty, kABInstantMessageServiceKey,
			kABInstantMessageServiceSkype, kABSocialProfileProperty,
			kABSocialProfileServiceTwitter, kABSocialProfileURLKey,
			kABMobileMeLabel, ABAddressBookErrorDomain, ABMultiValueIdentifiersErrorKey
		};
		ABPersonView *view = [[ABPersonView alloc] initWithFrame:NSZeroRect];

		(void)keys;
		[view setEditing:NO];
		[view setShouldShowLinkedPeople:YES];
		[view release];
	}
#endif
	return 0;
}
