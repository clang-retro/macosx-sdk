/*
 * ISyncManager.h: the object that registers clients and schemas with the sync engine (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

@class ISyncClient;
@class ISyncRecordSnapshot;

@interface ISyncManager : NSObject
+ (ISyncManager *)sharedManager;
- (BOOL)isEnabled;
- (ISyncClient *)registerClientWithIdentifier:(NSString *)clientId descriptionFilePath:(NSString *)descriptionFilePath;
- (void)unregisterClient:(ISyncClient *)client;
- (ISyncClient *)clientWithIdentifier:(NSString *)clientId;
- (BOOL)registerSchemaWithBundlePath:(NSString *)bundlePath;
- (void)unregisterSchemaWithName:(NSString *)schemaName;
- (ISyncRecordSnapshot *)snapshotOfRecordsInTruthWithEntityNames:(NSArray *)entityNames usingIdentifiersForClient:(ISyncClient *)client;
- (void)addRequestMode:(NSString *)mode;
- (void)removeRequestMode:(NSString *)mode;
- (NSArray *)requestModes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Tell the sync engine that the client has changes to sync (Mac OS X 10.5 and later). */
- (void)clientWithIdentifier:(NSString *)clientId needsSyncing:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
