/*
 * SKCameraNode.h: a node that sets the part of a scene that the view
 * shows (10.11).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@interface SKCameraNode : SKNode
- (BOOL)containsNode:(SKNode *)node;
- (NSSet *)containedNodeSet;
@end
