/*
 * addressbook.c: include the Address Book headers and call some of the
 * C functions, so that the program links against the stubs of
 * AddressBook (Mac OS X 10.2 and later). The block that tests
 * MAC_OS_X_VERSION_MIN_REQUIRED uses the people picker of 10.3.
 */
#include <AddressBook/AddressBook.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	ABAddressBookRef book = ABGetSharedAddressBook();
	ABSearchElementRef search;
	ABMutableMultiValueRef phones;
	ABPersonRef person;
	CFArrayRef found;

	if (book == NULL)
		return 0;
	search = ABPersonCreateSearchElement(kABLastNameProperty, NULL, NULL, CFSTR("Smith"), kABEqualCaseInsensitive);
	found = ABCopyArrayOfMatchingRecords(book, search);
	if (found != NULL)
		CFRelease(found);
	CFRelease(search);
	person = ABPersonCreate();
	phones = ABMultiValueCreateMutable();
	ABMultiValueAdd(phones, CFSTR("555-0100"), kABPhoneWorkLabel, NULL);
	ABRecordSetValue(person, kABPhoneProperty, phones);
	if (ABMultiValueCount(phones) != 1)
		return 1;
	CFRelease(phones);
	CFRelease(person);
	(void)ABLocalizedPropertyOrLabel(kABFirstNameProperty);
	{
		CFStringRef name = ABCopyLocalizedPropertyOrLabel(kABLastNameProperty);
		if (name != NULL)
			CFRelease(name);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		ABPickerRef picker = ABPickerCreate();
		ABPickerAddProperty(picker, kABEmailProperty);
	}
#endif
	return 0;
}
