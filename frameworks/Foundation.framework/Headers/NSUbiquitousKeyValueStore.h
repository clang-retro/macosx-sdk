/*
 * NSUbiquitousKeyValueStore.h: keys and values that the system keeps
 * the same on all the computers of a user (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSArray, NSDictionary, NSData, NSString;

/* A store of property list values that the system copies to the other
 * computers of the user. */
@interface NSUbiquitousKeyValueStore : NSObject {
@private
	id _retro_private1;
	id _retro_private2;
	id _retro_private3;
	void *_retro_private4;
	void *_retro_reserved[3];
}
+ (NSUbiquitousKeyValueStore *)defaultStore;
- (id)objectForKey:(NSString *)aKey;
- (void)setObject:(id)anObject forKey:(NSString *)aKey;
- (void)removeObjectForKey:(NSString *)aKey;
- (NSString *)stringForKey:(NSString *)aKey;
- (NSArray *)arrayForKey:(NSString *)aKey;
- (NSDictionary *)dictionaryForKey:(NSString *)aKey;
- (NSData *)dataForKey:(NSString *)aKey;
- (long long)longLongForKey:(NSString *)aKey;
- (double)doubleForKey:(NSString *)aKey;
- (BOOL)boolForKey:(NSString *)aKey;
- (void)setString:(NSString *)aString forKey:(NSString *)aKey;
- (void)setData:(NSData *)aData forKey:(NSString *)aKey;
- (void)setArray:(NSArray *)anArray forKey:(NSString *)aKey;
- (void)setDictionary:(NSDictionary *)aDictionary forKey:(NSString *)aKey;
- (void)setLongLong:(long long)value forKey:(NSString *)aKey;
- (void)setDouble:(double)value forKey:(NSString *)aKey;
- (void)setBool:(BOOL)value forKey:(NSString *)aKey;
- (NSDictionary *)dictionaryRepresentation;
- (BOOL)synchronize;
@end

/* The store posts this notification when a value changes on the server. */
FOUNDATION_EXPORT NSString * const NSUbiquitousKeyValueStoreDidChangeExternallyNotification;

/* The keys of the user info of the notification: the reason of the
 * change, and the array of the keys that changed. */
FOUNDATION_EXPORT NSString * const NSUbiquitousKeyValueStoreChangeReasonKey;
FOUNDATION_EXPORT NSString * const NSUbiquitousKeyValueStoreChangedKeysKey;

/* The reasons of a change. */
enum {
	NSUbiquitousKeyValueStoreServerChange,
	NSUbiquitousKeyValueStoreInitialSyncChange,
	NSUbiquitousKeyValueStoreQuotaViolationChange
};

#endif
