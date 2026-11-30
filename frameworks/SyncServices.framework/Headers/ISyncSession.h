/*
 * ISyncSession.h: one sync of a client: push changes, then pull changes (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

@class ISyncChange;
@class ISyncClient;
@class ISyncRecordSnapshot;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class ISyncRecordReference;
#endif

@interface ISyncSession : NSObject
/* Start a session. */
+ (ISyncSession *)beginSessionWithClient:(ISyncClient *)client entityNames:(NSArray *)entityNames beforeDate:(NSDate *)date;
+ (void)beginSessionInBackgroundWithClient:(ISyncClient *)client entityNames:(NSArray *)entityNames target:(id)target selector:(SEL)selector;
+ (void)cancelPreviousBeginSessionWithClient:(ISyncClient *)client;

/* Push. */
- (void)clientDidResetEntityNames:(NSArray *)entityNames;
- (void)clientWantsToPushAllRecordsForEntityNames:(NSArray *)entityNames;
- (BOOL)shouldPushChangesForEntityName:(NSString *)entityName;
- (BOOL)shouldPushAllRecordsForEntityName:(NSString *)entityName;
- (void)pushChange:(ISyncChange *)change;
- (void)pushChangesFromRecord:(NSDictionary *)record withIdentifier:(NSString *)recordId;
- (void)deleteRecordWithIdentifier:(NSString *)recordId;

/* Pull. */
- (BOOL)prepareToPullChangesForEntityNames:(NSArray *)entityNames beforeDate:(NSDate *)date;
- (void)prepareToPullChangesInBackgroundForEntityNames:(NSArray *)entityNames target:(id)target selector:(SEL)selector;
- (BOOL)shouldPullChangesForEntityName:(NSString *)entityName;
- (BOOL)shouldReplaceAllRecordsOnClientForEntityName:(NSString *)entityName;
- (NSEnumerator *)changeEnumeratorForEntityNames:(NSArray *)entityNames;
- (void)clientAcceptedChangesForRecordWithIdentifier:(NSString *)recordId formattedRecord:(NSDictionary *)formattedRecord newRecordIdentifier:(NSString *)recordIdentifier;
- (void)clientRefusedChangesForRecordWithIdentifier:(NSString *)recordId;
- (void)clientCommittedAcceptedChanges;
- (void)clientChangedRecordIdentifiers:(NSDictionary *)oldToNew;
- (void)clientLostRecordWithIdentifier:(NSString *)recordId shouldReplaceOnNextSync:(BOOL)flag;

/* End. */
- (BOOL)isCancelled;
- (void)cancelSyncing;
- (void)finishSyncing;

- (ISyncRecordSnapshot *)snapshotOfRecordsInTruth;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Record references (Mac OS X 10.5 and later). */
- (ISyncRecordReference *)recordReferenceForRecordWithIdentifier:(NSString *)recordId AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)recordIdentifierForReference:(ISyncRecordReference *)reference isModified:(BOOL *)isModified AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
