/*
 * ISyncCommon.h: the exceptions, notifications, keys and status values of Sync Services (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

/* The exceptions. */
extern NSString * const ISyncServerUnavailableException;
extern NSString * const ISyncSessionUnavailableException;
extern NSString * const ISyncSessionCancelledException;
extern NSString * const ISyncUnsupportedEntityException;
extern NSString * const ISyncInvalidEntityException;
extern NSString * const ISyncInvalidRecordException;
extern NSString * const ISyncClientAlreadySyncingException;
extern NSString * const ISyncDataDirectoryCorruptedException;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString * const ISyncClientDataCorruptedException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const ISyncDataReferenceException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* The error domain of Sync Services (Mac OS X 10.5 and later). */
extern NSString * const ISyncErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The keys of the user information of ISyncInvalidRecordException. */
extern NSString * const ISyncInvalidRecordsKey;
extern NSString * const ISyncInvalidRecordIdentifiersKey;
extern NSString * const ISyncInvalidRecordReasonsKey;

/* Posted when the sync engine becomes available or unavailable. */
extern NSString * const ISyncAvailabilityChangedNotification;

/* The key of the entity name of a record. */
extern NSString * const ISyncRecordEntityNameKey;

/* The run loop mode of the session methods. */
extern NSString * const ISyncSessionRunLoopMode;

/* The types of clients. */
extern NSString * const ISyncClientTypeApplication;
extern NSString * const ISyncClientTypeDevice;
extern NSString * const ISyncClientTypeServer;
extern NSString * const ISyncClientTypePeer;

/* The results of a sync. */
typedef enum {
	ISyncStatusRunning = 1,
	ISyncStatusSuccess,
	ISyncStatusWarnings,
	ISyncStatusErrors,
	ISyncStatusCancelled,
	ISyncStatusFailed,
	ISyncStatusNever
} ISyncStatus;

/* The data classes of Apple. */
extern NSString * const ISyncDataClass_Bookmarks;
extern NSString * const ISyncDataClass_Calendars;
extern NSString * const ISyncDataClass_Contacts;
