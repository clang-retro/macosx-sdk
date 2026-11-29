/*
 * NSPortNameServer.h: find ports by name.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString, NSPort;

/* The abstract class of the servers that find ports by name. */
@interface NSPortNameServer : NSObject
+ (NSPortNameServer *)systemDefaultPortNameServer;
- (NSPort *)portForName:(NSString *)name;
- (NSPort *)portForName:(NSString *)name host:(NSString *)host;
- (BOOL)registerPort:(NSPort *)port name:(NSString *)name;
- (BOOL)removePortForName:(NSString *)name;
@end

/* The name server of Mach ports: the bootstrap server. */
@interface NSMachBootstrapServer : NSPortNameServer
+ (id)sharedInstance;
- (NSPort *)portForName:(NSString *)name;
- (NSPort *)portForName:(NSString *)name host:(NSString *)host;
- (BOOL)registerPort:(NSPort *)port name:(NSString *)name;
- (NSPort *)servicePortWithName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The name server of message ports. */
@interface NSMessagePortNameServer : NSPortNameServer
+ (id)sharedInstance;
- (NSPort *)portForName:(NSString *)name;
- (NSPort *)portForName:(NSString *)name host:(NSString *)host;
@end

/* The name server of socket ports, which uses Bonjour. */
@interface NSSocketPortNameServer : NSPortNameServer
+ (id)sharedInstance;
- (NSPort *)portForName:(NSString *)name;
- (NSPort *)portForName:(NSString *)name host:(NSString *)host;
- (BOOL)registerPort:(NSPort *)port name:(NSString *)name;
- (BOOL)removePortForName:(NSString *)name;
- (NSPort *)portForName:(NSString *)name host:(NSString *)host nameServerPortNumber:(uint16_t)portNumber;
- (BOOL)registerPort:(NSPort *)port name:(NSString *)name nameServerPortNumber:(uint16_t)portNumber;
- (uint16_t)defaultNameServerPortNumber;
- (void)setDefaultNameServerPortNumber:(uint16_t)portNumber;
@end
