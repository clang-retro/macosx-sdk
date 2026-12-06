/*
 * GKPublicConstants.h: the constants of the GameKit framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* The modes of a peer-to-peer session. */
enum {
	GKSessionModeServer,
	GKSessionModeClient,
	GKSessionModePeer
};
typedef int GKSessionMode;

/* The states of a peer of a session. */
enum {
	GKPeerStateAvailable,
	GKPeerStateUnavailable,
	GKPeerStateConnected,
	GKPeerStateDisconnected,
	GKPeerStateConnecting
};
typedef int GKPeerConnectionState;

/* How a session sends data. */
enum {
	GKSendDataReliable,
	GKSendDataUnreliable
};
typedef int GKSendDataMode;
