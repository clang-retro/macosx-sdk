/*
 * NSHost.h: the names and the addresses of network hosts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString, NSArray, NSMutableArray;

/* A host on the network: its names and its addresses. */
@interface NSHost : NSObject {
@private
	NSArray *_retro_names;
	NSArray *_retro_addresses;
	void *_retro_reserved;
}
+ (NSHost *)currentHost;
+ (NSHost *)hostWithName:(NSString *)name;
+ (NSHost *)hostWithAddress:(NSString *)address;
+ (void)setHostCacheEnabled:(BOOL)flag;
+ (BOOL)isHostCacheEnabled;
+ (void)flushHostCache;
- (BOOL)isEqualToHost:(NSHost *)aHost;
- (NSString *)name;
- (NSArray *)names;
- (NSString *)address;
- (NSArray *)addresses;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSString *)localizedName;
#endif
@end
