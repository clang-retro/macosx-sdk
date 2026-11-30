/*
 * ABTypedefs.h: the property types, search comparisons and search
 * conjunctions of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#ifndef __ADDRESSBOOK_ABTYPEDEFS_H__
#define __ADDRESSBOOK_ABTYPEDEFS_H__

#include <AvailabilityMacros.h>

/* The bit that marks a multi-value property type. */
#define kABMultiValueMask 0x100

/* The type of the value of a property. */
typedef enum _ABPropertyType {
	kABErrorInProperty = 0x0,
	kABStringProperty = 0x1,
	kABIntegerProperty = 0x2,
	kABRealProperty = 0x3,
	kABDateProperty = 0x4,
	kABArrayProperty = 0x5,
	kABDictionaryProperty = 0x6,
	kABDataProperty = 0x7,
	kABMultiStringProperty = kABMultiValueMask | kABStringProperty,
	kABMultiIntegerProperty = kABMultiValueMask | kABIntegerProperty,
	kABMultiRealProperty = kABMultiValueMask | kABRealProperty,
	kABMultiDateProperty = kABMultiValueMask | kABDateProperty,
	kABMultiArrayProperty = kABMultiValueMask | kABArrayProperty,
	kABMultiDictionaryProperty = kABMultiValueMask | kABDictionaryProperty,
	kABMultiDataProperty = kABMultiValueMask | kABDataProperty
} ABPropertyType;

/* How a search element compares the value of a property. */
typedef enum _ABSearchComparison {
	kABEqual,
	kABNotEqual,
	kABLessThan,
	kABLessThanOrEqual,
	kABGreaterThan,
	kABGreaterThanOrEqual,
	kABEqualCaseInsensitive,
	kABContainsSubString,
	kABContainsSubStringCaseInsensitive,
	kABPrefixMatch,
	kABPrefixMatchCaseInsensitive,
	/* Mac OS X 10.3 and later */
	kABBitsInBitFieldMatch,
	/* Mac OS X 10.4 and later */
	kABDoesNotContainSubString,
	kABDoesNotContainSubStringCaseInsensitive,
	kABNotEqualCaseInsensitive,
	kABSuffixMatch,
	kABSuffixMatchCaseInsensitive,
	kABWithinIntervalAroundToday,
	kABWithinIntervalAroundTodayYearless,
	kABNotWithinIntervalAroundToday,
	kABNotWithinIntervalAroundTodayYearless,
	kABWithinIntervalFromToday,
	kABWithinIntervalFromTodayYearless,
	kABNotWithinIntervalFromToday,
	kABNotWithinIntervalFromTodayYearless
} ABSearchComparison;

/* How a search element joins its children. */
typedef enum _ABSearchConjunction {
	kABSearchAnd,
	kABSearchOr
} ABSearchConjunction;

/* The bits of the kABPersonFlags property (Mac OS X 10.3 and later). */
enum {
	kABShowAsMask = 000007,
	kABShowAsPerson = 000000,
	kABShowAsCompany = 000001,
	kABNameOrderingMask = 000070,
	kABDefaultNameOrdering = 000000,
	kABFirstNameFirst = 000040,
	kABLastNameFirst = 000020
};

#endif /* __ADDRESSBOOK_ABTYPEDEFS_H__ */
