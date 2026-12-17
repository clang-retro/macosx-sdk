/*
 * NSUserActivity.h: an activity of the user that the app can continue
 * on another device or show to Spotlight and Siri (10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@class NSString, NSDictionary, NSSet, NSURL, NSDate, NSError, NSInputStream, NSOutputStream;
@protocol NSUserActivityDelegate;

/* An activity of the user. */
@interface NSUserActivity : NSObject
- (instancetype)initWithActivityType:(NSString *)activityType;
@property (readonly, copy) NSString *activityType;
@property (copy) NSString *title;
@property (copy) NSDictionary *userInfo;
- (void)addUserInfoEntriesFromDictionary:(NSDictionary *)otherDictionary;
@property (copy) NSURL *webpageURL;
@property (copy) NSDate *expirationDate;
@property (copy) NSSet *keywords;
@property BOOL supportsContinuationStreams;
@property (assign) id <NSUserActivityDelegate> delegate;
@property BOOL needsSave;
- (void)becomeCurrent;
- (void)resignCurrent;
- (void)invalidate;
- (void)getContinuationStreamsWithCompletionHandler:(void (^)(NSInputStream *inputStream,
		NSOutputStream *outputStream, NSError *error))completionHandler;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
@property (copy) NSSet *requiredUserInfoKeys;
@property (getter=isEligibleForHandoff) BOOL eligibleForHandoff;
@property (getter=isEligibleForSearch) BOOL eligibleForSearch;
@property (getter=isEligibleForPublicIndexing) BOOL eligibleForPublicIndexing;
#endif
@end

FOUNDATION_EXPORT NSString * const NSUserActivityTypeBrowsingWeb;

/* The methods that tell the delegate about the activity. */
@protocol NSUserActivityDelegate <NSObject>
@optional
- (void)userActivityWillSave:(NSUserActivity *)userActivity;
- (void)userActivityWasContinued:(NSUserActivity *)userActivity;
- (void)userActivity:(NSUserActivity *)userActivity didReceiveInputStream:(NSInputStream *)inputStream
		outputStream:(NSOutputStream *)outputStream;
@end
#endif
