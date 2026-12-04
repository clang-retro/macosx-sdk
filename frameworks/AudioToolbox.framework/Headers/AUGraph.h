/*
 * AUGraph.h: the audio unit graph, a set of connected audio units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AUGraph_h__
#define __AUGraph_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <AudioUnit/AudioUnit.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A node of a graph. */
typedef SInt32 AUNode;

/* A graph of audio units. */
typedef struct OpaqueAUGraph *AUGraph;

/* The error codes of the graph functions. */
enum {
	kAUGraphErr_NodeNotFound = -10860,
	kAUGraphErr_InvalidConnection = -10861,
	kAUGraphErr_OutputNodeErr = -10862,
	kAUGraphErr_CannotDoInCurrentContext = -10863,
	kAUGraphErr_InvalidAudioUnit = -10864
};

/* The kinds of node interaction. */
enum {
	kAUNodeInteraction_Connection = 1,
	kAUNodeInteraction_InputCallback = 2
};

/* A connection from an output of one node to an input of another node. */
typedef struct AudioUnitNodeConnection {
	AUNode sourceNode;
	UInt32 sourceOutputNumber;
	AUNode destNode;
	UInt32 destInputNumber;
} AudioUnitNodeConnection;

/* A render callback that supplies an input of a node. */
typedef struct AUNodeRenderCallback {
	AUNode destNode;
	AudioUnitElement destInputNumber;
	AURenderCallbackStruct cback;
} AUNodeRenderCallback;

/* A connection or an input callback of a node. */
typedef struct AUNodeInteraction {
	UInt32 nodeInteractionType;
	union {
		AudioUnitNodeConnection connection;
		AUNodeRenderCallback inputCallback;
	} nodeInteraction;
} AUNodeInteraction;

extern OSStatus NewAUGraph(AUGraph *outGraph);
extern OSStatus DisposeAUGraph(AUGraph inGraph);

extern OSStatus AUGraphAddNode(AUGraph inGraph, const ComponentDescription *inDescription, AUNode *outNode) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphRemoveNode(AUGraph inGraph, AUNode inNode);
extern OSStatus AUGraphGetNodeCount(AUGraph inGraph, UInt32 *outNumberOfNodes);
extern OSStatus AUGraphGetIndNode(AUGraph inGraph, UInt32 inIndex, AUNode *outNode);
extern OSStatus AUGraphNodeInfo(AUGraph inGraph, AUNode inNode, ComponentDescription *outDescription, AudioUnit *outAudioUnit) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus AUGraphNewNodeSubGraph(AUGraph inGraph, AUNode *outNode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUGraphGetNodeInfoSubGraph(const AUGraph inGraph, const AUNode inNode, AUGraph *outSubGraph) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUGraphIsNodeSubGraph(const AUGraph inGraph, const AUNode inNode, Boolean *outFlag) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus AUGraphConnectNodeInput(AUGraph inGraph, AUNode inSourceNode, UInt32 inSourceOutputNumber, AUNode inDestNode, UInt32 inDestInputNumber);
extern OSStatus AUGraphSetNodeInputCallback(AUGraph inGraph, AUNode inDestNode, UInt32 inDestInputNumber, const AURenderCallbackStruct *inInputCallback) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphDisconnectNodeInput(AUGraph inGraph, AUNode inDestNode, UInt32 inDestInputNumber) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AUGraphClearConnections(AUGraph inGraph);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
/* Sets a render notification of the first audio unit interface (AUNTComponent.h) on the output unit of the graph. */
extern OSStatus AUGraphSetRenderNotification(AUGraph inGraph, AudioUnitRenderCallback inCallback, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* Removes a render notification that AUGraphSetRenderNotification set. */
extern OSStatus AUGraphRemoveRenderNotification(AUGraph inGraph, AudioUnitRenderCallback inCallback, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif
#endif
extern OSStatus AUGraphGetNumberOfInteractions(AUGraph inGraph, UInt32 *outNumInteractions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphGetInteractionInfo(AUGraph inGraph, UInt32 inInteractionIndex, AUNodeInteraction *outInteraction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphCountNodeInteractions(AUGraph inGraph, AUNode inNode, UInt32 *outNumInteractions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphGetNodeInteractions(AUGraph inGraph, AUNode inNode, UInt32 *ioNumInteractions, AUNodeInteraction *outInteractions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AUGraphUpdate(AUGraph inGraph, Boolean *outIsUpdated);

extern OSStatus AUGraphOpen(AUGraph inGraph);
extern OSStatus AUGraphClose(AUGraph inGraph);
extern OSStatus AUGraphInitialize(AUGraph inGraph);
extern OSStatus AUGraphUninitialize(AUGraph inGraph);
extern OSStatus AUGraphStart(AUGraph inGraph);
extern OSStatus AUGraphStop(AUGraph inGraph);
extern OSStatus AUGraphIsOpen(AUGraph inGraph, Boolean *outIsOpen);
extern OSStatus AUGraphIsInitialized(AUGraph inGraph, Boolean *outIsInitialized);
extern OSStatus AUGraphIsRunning(AUGraph inGraph, Boolean *outIsRunning);

extern OSStatus AUGraphGetCPULoad(AUGraph inGraph, Float32 *outAverageCPULoad) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AUGraphGetMaxCPULoad(AUGraph inGraph, Float32 *outMaxLoad) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AUGraphAddRenderNotify(AUGraph inGraph, AURenderCallback inCallback, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUGraphRemoveRenderNotify(AUGraph inGraph, AURenderCallback inCallback, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* The node functions from before 10.5. */
extern OSStatus AUGraphNewNode(AUGraph inGraph, const ComponentDescription *inDescription, UInt32 inClassDataSize, const void *inClassData, AUNode *outNode);
extern OSStatus AUGraphGetNodeInfo(AUGraph inGraph, AUNode inNode, ComponentDescription *outDescription, UInt32 *outClassDataSize, void **outClassData, AudioUnit *outAudioUnit);
extern OSStatus AUGraphGetNumberOfConnections(AUGraph inGraph, UInt32 *outNumConnections) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AUGraphGetConnectionInfo(AUGraph inGraph, UInt32 inConnectionIndex, AUNode *outSourceNode, UInt32 *outSourceOutputNumber, AUNode *outDestNode, UInt32 *outDestInputNumber) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AUGraphCountNodeConnections(AUGraph inGraph, AUNode inNode, UInt32 *outNumConnections) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AUGraphGetNodeConnections(AUGraph inGraph, AUNode inNode, AudioUnitNodeConnection *outConnections, UInt32 *ioNumConnections) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
