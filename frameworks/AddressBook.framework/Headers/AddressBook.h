/*
 * AddressBook.h: the umbrella header of the Address Book framework
 * (Mac OS X 10.2 and later). Objective-C programs get the classes, all
 * programs get the C interface. The views are in AddressBookUI.h.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#ifdef __OBJC__
#import <AddressBook/ABAddressBook.h>
#import <AddressBook/ABRecord.h>
#import <AddressBook/ABPerson.h>
#import <AddressBook/ABGroup.h>
#import <AddressBook/ABMultiValue.h>
#import <AddressBook/ABSearchElement.h>
#import <AddressBook/ABGlobals.h>
#endif

#include <AddressBook/ABTypedefs.h>
#include <AddressBook/ABGlobalsC.h>
#include <AddressBook/ABAddressBookC.h>
#include <AddressBook/ABPeoplePickerC.h>
