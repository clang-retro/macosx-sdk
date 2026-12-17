/*
 * SKCropNode.h: a node that masks its children with a mask node.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@interface SKCropNode : SKNode
@property (nonatomic, retain) SKNode *maskNode;
@end
