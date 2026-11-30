/*
 * ABAddressBookC.h: the C interface of the Address Book: the address
 * book, records, people, groups, search elements and multi-values.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#ifndef __ADDRESSBOOK_ABADDRESSBOOKC_H__
#define __ADDRESSBOOK_ABADDRESSBOOKC_H__

#include <AvailabilityMacros.h>
#include <stdbool.h>
#include <CoreFoundation/CoreFoundation.h>
#include <AddressBook/ABTypedefs.h>
#include <AddressBook/ABGlobalsC.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __ABAddressBookRef *ABAddressBookRef;
typedef void *ABRecordRef;
typedef struct __ABPerson *ABPersonRef;
typedef struct __ABGroup *ABGroupRef;
typedef struct __ABSearchElementRef *ABSearchElementRef;
typedef const struct __ABMultiValue *ABMultiValueRef;
typedef struct __ABMultiValue *ABMutableMultiValueRef;

/* The address book. */
extern ABAddressBookRef ABGetSharedAddressBook(void);
extern CFArrayRef ABCopyArrayOfMatchingRecords(ABAddressBookRef addressBook, ABSearchElementRef search);
extern bool ABSave(ABAddressBookRef addressBook);
extern bool ABHasUnsavedChanges(ABAddressBookRef addressBook);
extern ABPersonRef ABGetMe(ABAddressBookRef addressBook);
extern void ABSetMe(ABAddressBookRef addressBook, ABPersonRef moi);
extern CFStringRef ABCopyRecordTypeFromUniqueId(ABAddressBookRef addressBook, CFStringRef uniqueId) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern int ABAddPropertiesAndTypes(ABAddressBookRef addressBook, CFStringRef recordType, CFDictionaryRef propertiesAndTypes);
extern int ABRemoveProperties(ABAddressBookRef addressBook, CFStringRef recordType, CFArrayRef properties);
extern CFArrayRef ABCopyArrayOfPropertiesForRecordType(ABAddressBookRef addressBook, CFStringRef recordType);
extern ABPropertyType ABTypeOfProperty(ABAddressBookRef addressBook, CFStringRef recordType, CFStringRef property);
extern ABRecordRef ABCopyRecordForUniqueId(ABAddressBookRef addressBook, CFStringRef uniqueId);
extern bool ABAddRecord(ABAddressBookRef addressBook, ABRecordRef record);
extern bool ABRemoveRecord(ABAddressBookRef addressBook, ABRecordRef record);
extern CFArrayRef ABCopyArrayOfAllPeople(ABAddressBookRef addressBook);
extern CFArrayRef ABCopyArrayOfAllGroups(ABAddressBookRef addressBook);
extern CFStringRef ABCreateFormattedAddressFromDictionary(ABAddressBookRef addressBook, CFDictionaryRef address) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFStringRef ABCopyDefaultCountryCode(ABAddressBookRef addressBook) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Records. */
extern ABRecordRef ABRecordCreateCopy(ABRecordRef record) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef ABRecordCopyRecordType(ABRecordRef record);
extern CFTypeRef ABRecordCopyValue(ABRecordRef record, CFStringRef property);
extern bool ABRecordSetValue(ABRecordRef record, CFStringRef property, CFTypeRef value);
extern bool ABRecordRemoveValue(ABRecordRef record, CFStringRef property);
extern bool ABRecordIsReadOnly(ABRecordRef record) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef ABRecordCopyUniqueId(ABRecordRef record);

/* People. */
extern ABPersonRef ABPersonCreate(void);
extern ABPersonRef ABPersonCreateWithVCardRepresentation(CFDataRef vCard);
extern CFDataRef ABPersonCopyVCardRepresentation(ABPersonRef person);
extern CFArrayRef ABPersonCopyParentGroups(ABPersonRef person);
extern ABSearchElementRef ABPersonCreateSearchElement(CFStringRef property, CFStringRef label, CFStringRef key, CFTypeRef value, ABSearchComparison comparison);

/* The image of a person. */
typedef void (*ABImageClientCallback)(CFDataRef imageData, int tag, void *refcon);
extern bool ABPersonSetImageData(ABPersonRef person, CFDataRef imageData);
extern CFDataRef ABPersonCopyImageData(ABPersonRef person);
extern int ABBeginLoadingImageDataForClient(ABPersonRef person, ABImageClientCallback callback, void *refcon);
extern void ABCancelLoadingImageDataForTag(int tag);

/* Groups. */
extern ABGroupRef ABGroupCreate(void);
extern CFArrayRef ABGroupCopyArrayOfAllMembers(ABGroupRef group);
extern bool ABGroupAddMember(ABGroupRef group, ABPersonRef personToAdd);
extern bool ABGroupRemoveMember(ABGroupRef group, ABPersonRef personToRemove);
extern CFArrayRef ABGroupCopyArrayOfAllSubgroups(ABGroupRef group);
extern bool ABGroupAddGroup(ABGroupRef group, ABGroupRef groupToAdd);
extern bool ABGroupRemoveGroup(ABGroupRef group, ABGroupRef groupToRemove);
extern CFArrayRef ABGroupCopyParentGroups(ABGroupRef group);
extern bool ABGroupSetDistributionIdentifier(ABGroupRef group, ABPersonRef person, CFStringRef property, CFStringRef identifier);
extern CFStringRef ABGroupCopyDistributionIdentifier(ABGroupRef group, ABPersonRef person, CFStringRef property);
extern ABSearchElementRef ABGroupCreateSearchElement(CFStringRef property, CFStringRef label, CFStringRef key, CFTypeRef value, ABSearchComparison comparison);

/* Search elements. */
extern ABSearchElementRef ABSearchElementCreateWithConjunction(ABSearchConjunction conjunction, CFArrayRef childrenSearchElement);
extern bool ABSearchElementMatchesRecord(ABSearchElementRef searchElement, ABRecordRef record);

/* Multi-values. */
extern ABMultiValueRef ABMultiValueCreate(void);
extern unsigned ABMultiValueCount(ABMultiValueRef multiValue);
extern CFTypeRef ABMultiValueCopyValueAtIndex(ABMultiValueRef multiValue, int index);
extern CFStringRef ABMultiValueCopyLabelAtIndex(ABMultiValueRef multiValue, int index);
extern CFStringRef ABMultiValueCopyPrimaryIdentifier(ABMultiValueRef multiValue);
extern int ABMultiValueIndexForIdentifier(ABMultiValueRef multiValue, CFStringRef identifier);
extern CFStringRef ABMultiValueCopyIdentifierAtIndex(ABMultiValueRef multiValue, int index);
extern ABPropertyType ABMultiValuePropertyType(ABMultiValueRef multiValue);
extern ABMultiValueRef ABMultiValueCreateCopy(ABMultiValueRef multiValue);

/* Mutable multi-values. */
extern ABMutableMultiValueRef ABMultiValueCreateMutable(void);
extern bool ABMultiValueAdd(ABMutableMultiValueRef multiValue, CFTypeRef value, CFStringRef label, CFStringRef *outIdentifier);
extern bool ABMultiValueInsert(ABMutableMultiValueRef multiValue, CFTypeRef value, CFStringRef label, int index, CFStringRef *outIdentifier);
extern bool ABMultiValueRemove(ABMutableMultiValueRef multiValue, int index);
extern bool ABMultiValueReplaceValue(ABMutableMultiValueRef multiValue, CFTypeRef value, int index);
extern bool ABMultiValueReplaceLabel(ABMutableMultiValueRef multiValue, CFStringRef label, int index);
extern bool ABMultiValueSetPrimaryIdentifier(ABMutableMultiValueRef multiValue, CFStringRef identifier);
extern ABMutableMultiValueRef ABMultiValueCreateMutableCopy(ABMultiValueRef multiValue);

#ifdef __cplusplus
}
#endif

#endif /* __ADDRESSBOOK_ABADDRESSBOOKC_H__ */
