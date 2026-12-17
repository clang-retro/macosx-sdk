/*
 * GKGraph.h: pathfinding graphs: a general graph, a grid and a graph
 * around obstacles.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GKGraphNode.h>

@class GKPolygonObstacle;

@interface GKGraph : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly) NSArray *nodes;
+ (instancetype)graphWithNodes:(NSArray *)nodes;
- (instancetype)initWithNodes:(NSArray *)nodes;
- (void)connectNodeToLowestCostNode:(GKGraphNode *)node bidirectional:(BOOL)bidirectional;
- (void)removeNodes:(NSArray *)nodes;
- (void)addNodes:(NSArray *)nodes;
- (NSArray *)findPathFromNode:(GKGraphNode *)startNode toNode:(GKGraphNode *)endNode;
@end

/* A rectangular grid of nodes. */
@interface GKGridGraph : GKGraph
@property (nonatomic, readonly) vector_int2 gridOrigin;
@property (nonatomic, readonly) NSUInteger gridWidth;
@property (nonatomic, readonly) NSUInteger gridHeight;
@property (nonatomic, readonly) BOOL diagonalsAllowed;
+ (instancetype)graphFromGridStartingAt:(vector_int2)position width:(int)width height:(int)height
		diagonalsAllowed:(BOOL)diagonalsAllowed;
- (instancetype)initFromGridStartingAt:(vector_int2)position width:(int)width height:(int)height
		diagonalsAllowed:(BOOL)diagonalsAllowed;
- (GKGridGraphNode *)nodeAtGridPosition:(vector_int2)position;
- (void)connectNodeToAdjacentNodes:(GKGridGraphNode *)node;
@end

/* A graph of the paths around polygon obstacles. */
@interface GKObstacleGraph : GKGraph
@property (nonatomic, readonly) NSArray *obstacles;
@property (nonatomic, readonly) float bufferRadius;
+ (instancetype)graphWithObstacles:(NSArray *)obstacles bufferRadius:(float)bufferRadius;
- (instancetype)initWithObstacles:(NSArray *)obstacles bufferRadius:(float)bufferRadius;
- (void)connectNodeUsingObstacles:(GKGraphNode2D *)node;
- (void)addObstacles:(NSArray *)obstacles;
- (void)removeObstacles:(NSArray *)obstacles;
- (void)removeAllObstacles;
- (NSArray *)nodesForObstacle:(GKPolygonObstacle *)obstacle;
@end
