/*
 * CARemoteLayerServer.h: the server that shows the layer trees of
 * other processes (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#include <mach/mach.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The server of the process. Do not make a subclass of it. */
@interface CARemoteLayerServer : NSObject
+ (CARemoteLayerServer *)sharedServer;
/* The Mach port with which clients connect to the server. */
- (mach_port_t)serverPort;
@end

/* Make a layer in the server that shows the layer tree of the client CLIENT_ID. */
@interface CALayer (CARemoteLayer)
+ (CALayer *)layerWithRemoteClientId:(uint32_t)client_id;
@end
#endif
