/*
 * NSPersistentStoreCoordinator.h: the object that joins the persistent
 * stores of a model into one store for the contexts (Mac OS X 10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

@class NSManagedObjectID;
@class NSManagedObjectModel;
@class NSPersistentStore;

/* The types of the persistent stores. */
COREDATA_EXTERN NSString * const NSSQLiteStoreType;
COREDATA_EXTERN NSString * const NSXMLStoreType;
COREDATA_EXTERN NSString * const NSBinaryStoreType;
COREDATA_EXTERN NSString * const NSInMemoryStoreType;

/* The keys of the metadata of a store. */
COREDATA_EXTERN NSString * const NSStoreTypeKey;
COREDATA_EXTERN NSString * const NSStoreUUIDKey;

/* The notification that the stores changed, and its keys. */
COREDATA_EXTERN NSString * const NSPersistentStoreCoordinatorStoresDidChangeNotification;
COREDATA_EXTERN NSString * const NSAddedPersistentStoresKey;
COREDATA_EXTERN NSString * const NSRemovedPersistentStoresKey;
COREDATA_EXTERN NSString * const NSUUIDChangedPersistentStoresKey;

/* The options of addPersistentStoreWithType:configuration:URL:options:error:. */
COREDATA_EXTERN NSString * const NSReadOnlyPersistentStoreOption;
COREDATA_EXTERN NSString * const NSValidateXMLStoreOption;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Mac OS X 10.5 and later. */
COREDATA_EXTERN NSString * const NSPersistentStoreCoordinatorWillRemoveStoreNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSPersistentStoreTimeoutOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSSQLitePragmasOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSSQLiteAnalyzeOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSIgnorePersistentStoreVersioningOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigratePersistentStoresAutomaticallyOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSStoreModelVersionHashesKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSStoreModelVersionIdentifiersKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSPersistentStoreOSCompatibility AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

@interface NSPersistentStoreCoordinator : NSObject <NSLocking>
{
@private
	void *_retro_NSPersistentStoreCoordinator_reserved[7];
}
- (id)initWithManagedObjectModel:(NSManagedObjectModel *)model;
- (NSManagedObjectModel *)managedObjectModel;
- (NSArray *)persistentStores;
- (id)persistentStoreForURL:(NSURL *)URL;
- (NSURL *)URLForPersistentStore:(id)store;
- (id)addPersistentStoreWithType:(NSString *)storeType configuration:(NSString *)configuration URL:(NSURL *)storeURL options:(NSDictionary *)options error:(NSError **)error;
- (BOOL)removePersistentStore:(id)store error:(NSError **)error;
- (id)migratePersistentStore:(id)store toURL:(NSURL *)URL options:(NSDictionary *)options withType:(NSString *)storeType error:(NSError **)error;
- (NSManagedObjectID *)managedObjectIDForURIRepresentation:(NSURL *)url;
- (void)lock;
- (void)unlock;
- (BOOL)tryLock;
+ (NSDictionary *)metadataForPersistentStoreWithURL:(NSURL *)url error:(NSError **)error;
- (NSDictionary *)metadataForPersistentStore:(id)store;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (NSDictionary *)registeredStoreTypes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (void)registerStoreClass:(Class)storeClass forStoreType:(NSString *)storeType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSDictionary *)metadataForPersistentStoreOfType:(NSString *)storeType URL:(NSURL *)url error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)setMetadata:(NSDictionary *)metadata forPersistentStoreOfType:(NSString *)storeType URL:(NSURL *)url error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setMetadata:(NSDictionary *)metadata forPersistentStore:(NSPersistentStore *)store AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)setURL:(NSURL *)url forPersistentStore:(NSPersistentStore *)store AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The options of -addPersistentStoreWithType:configuration:URL:options:error:
   of 10.6: infer the mapping model of a migration, and vacuum an SQLite
   store only on request. */
COREDATA_EXTERN NSString * const NSInferMappingModelAutomaticallyOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSSQLiteManualVacuumOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The options of the external records of an SQLite store (10.6), and
   the values of NSExternalRecordsFileFormatOption. */
COREDATA_EXTERN NSString * const NSExternalRecordsDirectoryOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSExternalRecordExtensionOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSExternalRecordsFileFormatOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSXMLExternalRecordType AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSBinaryExternalRecordType AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the dictionary that +elementsDerivedFromExternalRecordURL:
   returns (10.6). */
COREDATA_EXTERN NSString * const NSEntityNameInPathKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSStoreUUIDInPathKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSStorePathKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSModelPathKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
COREDATA_EXTERN NSString * const NSObjectURIKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The options of a store in iCloud: the name and the URL of the
   ubiquitous content (10.7). */
COREDATA_EXTERN NSString * const NSPersistentStoreUbiquitousContentNameKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
COREDATA_EXTERN NSString * const NSPersistentStoreUbiquitousContentURLKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Posted when the coordinator imported changes from iCloud (10.7). */
COREDATA_EXTERN NSString * const NSPersistentStoreDidImportUbiquitousContentChangesNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
