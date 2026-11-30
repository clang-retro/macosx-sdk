/*
 * CalCalendarStoreErrors.h: the error domain and error codes of the
 * Calendar Store.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>

extern NSString * const CalCalendarStoreErrorDomain;

enum {
	CalCalendarNotEditableError = 1025,
	CalDateInvalidError = 1026,
	CalCalendarNotInRepository = 1027,
	CalCalendarTitleNotUniqueError = 1028
};
