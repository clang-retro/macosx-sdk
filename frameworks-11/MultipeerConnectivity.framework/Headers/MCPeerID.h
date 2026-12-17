/*
 * MCPeerID.h: the identity of a peer in a multipeer session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Multipeer Connectivity documentation.
 */
#import <MultipeerConnectivity/MCDefines.h>

/* One peer. */
@interface MCPeerID : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithDisplayName:(NSString *)myDisplayName;
@property (readonly) NSString *displayName;
@end
