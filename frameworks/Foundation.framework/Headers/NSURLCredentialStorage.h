/*
 * NSURLCredentialStorage.h: the store of the credentials (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDictionary, NSString, NSURLCredential, NSURLProtectionSpace;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLCredentialStorageInternal;
#endif

/* Keeps the credentials of each protection space. */
@interface NSURLCredentialStorage : NSObject {
@private
	void *_retro_internal;
}
+ (NSURLCredentialStorage *)sharedCredentialStorage;
- (NSDictionary *)credentialsForProtectionSpace:(NSURLProtectionSpace *)space;
- (NSDictionary *)allCredentials;
- (void)setCredential:(NSURLCredential *)credential forProtectionSpace:(NSURLProtectionSpace *)space;
- (void)removeCredential:(NSURLCredential *)credential forProtectionSpace:(NSURLProtectionSpace *)space;
- (NSURLCredential *)defaultCredentialForProtectionSpace:(NSURLProtectionSpace *)space;
- (void)setDefaultCredential:(NSURLCredential *)credential forProtectionSpace:(NSURLProtectionSpace *)space;
@end

FOUNDATION_EXPORT NSString * const NSURLCredentialStorageChangedNotification;
