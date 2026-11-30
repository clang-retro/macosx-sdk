/*
 * CBIdentity.h: the users and groups of an identity authority.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Collaboration framework documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>
#include <Security/Security.h>
#include <sys/types.h>

@class CBIdentityAuthority;

@interface CBIdentity : NSObject <NSCoding, NSCopying> {
	void *_retro_CBIdentity_reserved[4];
}
+ (CBIdentity *)identityWithName:(NSString *)name
                       authority:(CBIdentityAuthority *)authority;
+ (CBIdentity *)identityWithUUIDString:(NSString *)uuid
                             authority:(CBIdentityAuthority *)authority;
+ (CBIdentity *)identityWithPersistentReference:(NSData *)data;
- (CBIdentityAuthority *)authority;
- (NSString *)UUIDString;
- (NSString *)fullName;
- (NSString *)posixName;
- (NSArray *)aliases;
- (NSString *)emailAddress;
- (NSImage *)image;
- (NSData *)persistentReference;
- (BOOL)isHidden;
- (BOOL)isMemberOfGroup:(id)group;
@end

@interface CBUserIdentity : CBIdentity
+ (CBUserIdentity *)userIdentityWithPosixUID:(uid_t)uid
                                   authority:(CBIdentityAuthority *)authority;
- (uid_t)posixUID;
- (SecCertificateRef)certificate;
- (BOOL)isEnabled;
- (BOOL)authenticateWithPassword:(NSString *)password;
@end

@interface CBGroupIdentity : CBIdentity
+ (CBGroupIdentity *)groupIdentityWithPosixGID:(gid_t)gid
                                     authority:(CBIdentityAuthority *)authority;
- (gid_t)posixGID;
- (NSArray *)members;
@end
