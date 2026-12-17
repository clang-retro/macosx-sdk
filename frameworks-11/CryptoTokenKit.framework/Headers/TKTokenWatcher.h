/*
 * TKTokenWatcher.h: an object that tells when tokens come and go
 * (macOS 10.12 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CryptoTokenKit documentation.
 */
#import <CryptoTokenKit/TKError.h>

/* An object that watches the tokens. */
@interface TKTokenWatcher : NSObject
@property (readonly) NSArray *tokenIDs;
- (instancetype)initWithInsertionHandler:(void (^)(NSString *tokenID))insertionHandler;
- (void)setInsertionHandler:(void (^)(NSString *tokenID))insertionHandler;
- (void)addRemovalHandler:(void (^)(NSString *tokenID))removalHandler forTokenID:(NSString *)tokenID;
@end
