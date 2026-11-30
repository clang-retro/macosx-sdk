/*
 * ISyncClient.h: a client of the sync engine: an application, a device, a server or a peer (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>
#import <SyncServices/ISyncCommon.h>

@interface ISyncClient : NSObject
- (NSString *)clientIdentifier;
- (NSString *)clientType;
- (NSString *)displayName;
- (void)setDisplayName:(NSString *)displayName;
- (NSString *)imagePath;
- (void)setImagePath:(NSString *)path;
- (NSArray *)supportedEntityNames;
- (NSArray *)enabledEntityNames;
- (BOOL)isEnabledForEntityName:(NSString *)entityName;
- (void)setEnabled:(BOOL)flag forEntityNames:(NSArray *)entityNames;
- (BOOL)canPushChangesForEntityName:(NSString *)entityName;
- (BOOL)canPullChangesForEntityName:(NSString *)entityName;
- (NSDate *)lastSyncDateForEntityName:(NSString *)entityName;
- (ISyncStatus)lastSyncStatusForEntityName:(NSString *)entityName;
- (id)objectForKey:(NSString *)key;
- (void)setObject:(id)value forKey:(NSString *)key;
- (BOOL)shouldSynchronizeWithClientsOfType:(NSString *)clientType;
- (void)setShouldSynchronize:(BOOL)flag withClientsOfType:(NSString *)clientType;
- (BOOL)shouldReplaceClientRecordsForEntityName:(NSString *)entityName;
- (void)setShouldReplaceClientRecords:(BOOL)flag forEntityNames:(NSArray *)entityNames;
- (void)setSyncAlertHandler:(id)handler selector:(SEL)selector;
- (BOOL)formatsRelationships;
- (void)setFormatsRelationships:(BOOL)flag;
- (NSArray *)filters;
- (void)setFilters:(NSArray *)filters;
@end
