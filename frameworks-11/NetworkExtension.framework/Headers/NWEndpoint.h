/*
 * NWEndpoint.h: a network endpoint and a host endpoint, for the flows
 * of app proxy providers. The classes are in the Network library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>

/* The base class of a network endpoint. */
@interface NWEndpoint : NSObject <NSSecureCoding, NSCopying>
@end

/* An endpoint that is a host name or address and a port. */
@interface NWHostEndpoint : NWEndpoint
+ (instancetype)endpointWithHostname:(NSString *)hostname port:(NSString *)port;
@property (readonly) NSString *hostname;
@property (readonly) NSString *port;
@end
