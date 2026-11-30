/*
 * ABGlobalsC.h: the names of the properties, labels, record types and
 * notifications of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 *
 * C and Objective-C use the same constants. In Objective-C their type
 * is NSString *, in C it is CFStringRef. The two types are toll-free
 * bridged.
 */
#ifndef __ADDRESSBOOK_ABGLOBALSC_H__
#define __ADDRESSBOOK_ABGLOBALSC_H__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __OBJC__
@class NSString;
#define AB_STRING NSString *
#else
#define AB_STRING CFStringRef
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Properties of all records. */
extern AB_STRING const kABUIDProperty;
extern AB_STRING const kABCreationDateProperty;
extern AB_STRING const kABModificationDateProperty;

/* Properties of a person. */
extern AB_STRING const kABFirstNameProperty;
extern AB_STRING const kABLastNameProperty;
extern AB_STRING const kABFirstNamePhoneticProperty;
extern AB_STRING const kABLastNamePhoneticProperty;
extern AB_STRING const kABNicknameProperty;
extern AB_STRING const kABMaidenNameProperty;
extern AB_STRING const kABBirthdayProperty;
extern AB_STRING const kABOrganizationProperty;
extern AB_STRING const kABJobTitleProperty;
extern AB_STRING const kABHomePageProperty;
extern AB_STRING const kABURLsProperty AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern AB_STRING const kABHomePageLabel AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern AB_STRING const kABEmailProperty;
extern AB_STRING const kABEmailWorkLabel;
extern AB_STRING const kABEmailHomeLabel;
extern AB_STRING const kABAddressProperty;
extern AB_STRING const kABAddressStreetKey;
extern AB_STRING const kABAddressCityKey;
extern AB_STRING const kABAddressStateKey;
extern AB_STRING const kABAddressZIPKey;
extern AB_STRING const kABAddressCountryKey;
extern AB_STRING const kABAddressCountryCodeKey;
extern AB_STRING const kABAddressHomeLabel;
extern AB_STRING const kABAddressWorkLabel;
extern AB_STRING const kABOtherDatesProperty AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABAnniversaryLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABRelatedNamesProperty AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABFatherLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABMotherLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABParentLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABBrotherLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABSisterLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABChildLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABFriendLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABSpouseLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABPartnerLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABAssistantLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABManagerLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABDepartmentProperty AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABPersonFlags;
extern AB_STRING const kABPhoneProperty;
extern AB_STRING const kABPhoneWorkLabel;
extern AB_STRING const kABPhoneHomeLabel;
extern AB_STRING const kABPhoneMobileLabel;
extern AB_STRING const kABPhoneMainLabel;
extern AB_STRING const kABPhoneHomeFAXLabel;
extern AB_STRING const kABPhoneWorkFAXLabel;
extern AB_STRING const kABPhonePagerLabel;
extern AB_STRING const kABAIMInstantProperty;
extern AB_STRING const kABAIMWorkLabel;
extern AB_STRING const kABAIMHomeLabel;
extern AB_STRING const kABJabberInstantProperty;
extern AB_STRING const kABJabberWorkLabel;
extern AB_STRING const kABJabberHomeLabel;
extern AB_STRING const kABMSNInstantProperty;
extern AB_STRING const kABMSNWorkLabel;
extern AB_STRING const kABMSNHomeLabel;
extern AB_STRING const kABYahooInstantProperty;
extern AB_STRING const kABYahooWorkLabel;
extern AB_STRING const kABYahooHomeLabel;
extern AB_STRING const kABICQInstantProperty;
extern AB_STRING const kABICQWorkLabel;
extern AB_STRING const kABICQHomeLabel;
extern AB_STRING const kABNoteProperty;
extern AB_STRING const kABMiddleNameProperty;
extern AB_STRING const kABMiddleNamePhoneticProperty;
extern AB_STRING const kABTitleProperty;
extern AB_STRING const kABSuffixProperty;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
extern AB_STRING const kABCalendarURIsProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Generic labels. */
extern AB_STRING const kABWorkLabel;
extern AB_STRING const kABHomeLabel;
extern AB_STRING const kABOtherLabel;

/* Properties of a group. */
extern AB_STRING const kABGroupNameProperty;

/* Record types. */
extern AB_STRING const kABPersonRecordType;
extern AB_STRING const kABGroupRecordType;

/* Notifications and the keys of their user info. */
extern AB_STRING const kABDatabaseChangedNotification;
extern AB_STRING const kABDatabaseChangedExternallyNotification;
extern AB_STRING const kABInsertedRecords AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABUpdatedRecords AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern AB_STRING const kABDeletedRecords;

/* Return the localized name of a property or label. */
extern AB_STRING ABLocalizedPropertyOrLabel(AB_STRING propertyOrLabel);

/* The same for C programs: the caller releases the string. */
extern CFStringRef ABCopyLocalizedPropertyOrLabel(CFStringRef labelOrProperty);

#ifdef __cplusplus
}
#endif

#endif /* __ADDRESSBOOK_ABGLOBALSC_H__ */
