/*
 * GKGraphNode.h: the nodes of a pathfinding graph.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

/* A node with connections to other nodes. */
@interface GKGraphNode : NSObject <NSSecureCoding>
@property (nonatomic, readonly) NSArray *connectedNodes;
- (instancetype)init;
- (void)addConnectionsToNodes:(NSArray *)nodes bidirectional:(BOOL)bidirectional;
- (void)removeConnectionsToNodes:(NSArray *)nodes bidirectional:(BOOL)bidirectional;
- (float)estimatedCostToNode:(GKGraphNode *)node;
- (float)costToNode:(GKGraphNode *)node;
- (NSArray *)findPathToNode:(GKGraphNode *)goalNode;
- (NSArray *)findPathFromNode:(GKGraphNode *)startNode;
@end

/* A node at a 2D position. */
@interface GKGraphNode2D : GKGraphNode
@property (nonatomic) vector_float2 position;
+ (instancetype)nodeWithPoint:(vector_float2)point;
- (instancetype)initWithPoint:(vector_float2)point;
@end

/* A node of a grid graph. */
@interface GKGridGraphNode : GKGraphNode
@property (nonatomic, readonly) vector_int2 gridPosition;
+ (instancetype)nodeWithGridPosition:(vector_int2)gridPosition;
- (instancetype)initWithGridPosition:(vector_int2)gridPosition;
@end
