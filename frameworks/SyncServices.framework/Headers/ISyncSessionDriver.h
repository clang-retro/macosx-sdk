/*
 * ISyncSessionDriver.h: an object that runs a sync session for a data
 * source (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class ISyncChange;
@class ISyncClient;
@class ISyncSession;

/* The sync modes that a data source can ask for. */
enum {
	ISyncSessionDriverModeFast = 1,
	ISyncSessionDriverModeSlow = 2,
	ISyncSessionDriverModeRefresh = 3
};
typedef NSUInteger ISyncSessionDriverMode;

/* The results of -applyChange:forEntityName:remappedRecordIdentifier:formattedRecord:error:. */
enum {
	ISyncSessionDriverChangeRefused = 0,
	ISyncSessionDriverChangeAccepted = 1,
	ISyncSessionDriverChangeIgnored = 2,
	ISyncSessionDriverChangeError = 3
};
typedef NSUInteger ISyncSessionDriverChangeResult;

/* The object that supplies the client, the schemas and the records. */
@protocol ISyncSessionDriverDataSource <NSObject>
@required
- (NSString *)clientIdentifier;
- (NSURL *)clientDescriptionURL;
- (NSArray *)schemaBundleURLs;
- (ISyncSessionDriverMode)preferredSyncModeForEntityName:(NSString *)entityName;
- (NSDictionary *)recordsForEntityName:(NSString *)entityName moreComing:(BOOL *)moreComing error:(NSError **)outError;
- (ISyncSessionDriverChangeResult)applyChange:(ISyncChange *)change forEntityName:(NSString *)entityName remappedRecordIdentifier:(NSString **)outRecordIdentifier formattedRecord:(NSDictionary **)outRecord error:(NSError **)outError;
- (BOOL)deleteAllRecordsForEntityName:(NSString *)entityName error:(NSError **)outError;
@optional
- (NSArray *)entityNamesToSync;
- (NSArray *)entityNamesToPull;
- (NSDictionary *)changedRecordsForEntityName:(NSString *)entityName moreComing:(BOOL *)moreComing error:(NSError **)outError;
- (NSArray *)changesForEntityName:(NSString *)entityName moreComing:(BOOL *)moreComing error:(NSError **)outError;
- (NSArray *)identifiersForRecordsToDeleteForEntityName:(NSString *)entityName moreComing:(BOOL *)moreComing error:(NSError **)outError;
@end

@interface ISyncSessionDriver : NSObject
+ (ISyncSessionDriver *)sessionDriverWithDataSource:(id <ISyncSessionDriverDataSource>)dataSource;
- (id <ISyncSessionDriverDataSource>)dataSource;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (BOOL)handlesSyncAlerts;
- (void)setHandlesSyncAlerts:(BOOL)flag;
- (BOOL)sync;
- (BOOL)startAsynchronousSync:(NSError **)outError;
- (ISyncClient *)client;
- (ISyncSession *)session;
- (NSError *)lastError;
- (void)finishSyncing;
@end

/* The methods that the delegate of a session driver can implement. */
@interface NSObject (ISyncSessionDriverDelegate)
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender didRegisterClientAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender willNegotiateAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender didNegotiateAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender willPushAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender didPushAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender willPullAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender didPullAndReturnError:(NSError **)outError;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender willFinishSessionAndReturnError:(NSError **)outError;
- (void)sessionDriverDidFinishSession:(ISyncSessionDriver *)sender;
- (void)sessionDriverWillCancelSession:(ISyncSessionDriver *)sender;
- (void)sessionDriverDidCancelSession:(ISyncSessionDriver *)sender;
- (BOOL)sessionDriver:(ISyncSessionDriver *)sender didReceiveSyncAlertAndReturnError:(NSError **)outError;
@end

#endif
