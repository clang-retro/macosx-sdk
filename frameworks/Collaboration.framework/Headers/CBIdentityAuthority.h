/*
 * CBIdentityAuthority.h: the authorities that keep users and groups:
 * the local computer and the managed network directory.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Collaboration framework documentation.
 */
#import <Foundation/Foundation.h>

@interface CBIdentityAuthority : NSObject {
	void *_retro_CBIdentityAuthority_reserved[2];
}
+ (CBIdentityAuthority *)localIdentityAuthority;
+ (CBIdentityAuthority *)managedIdentityAuthority;
+ (CBIdentityAuthority *)defaultIdentityAuthority;
- (NSString *)localizedName;
@end
