/*
 * SKNode.h: the base class of the nodes of a scene. A node has a
 * position, a scale, a rotation and children, and runs actions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class SKAction, SKPhysicsBody, SKScene, SKTexture, SKView;

@interface SKNode : NSResponder <NSCopying, NSSecureCoding>

+ (instancetype)node;
+ (instancetype)nodeWithFileNamed:(NSString *)filename;
- (instancetype)init;

@property (nonatomic, readonly) CGRect frame;
- (CGRect)calculateAccumulatedFrame;

@property (nonatomic) CGPoint position;
@property (nonatomic) CGFloat zPosition;
@property (nonatomic) CGFloat zRotation;
@property (nonatomic) CGFloat xScale;
@property (nonatomic) CGFloat yScale;
@property (nonatomic) CGFloat speed;
@property (nonatomic) CGFloat alpha;
@property (nonatomic, getter=isPaused) BOOL paused;
@property (nonatomic, getter=isHidden) BOOL hidden;
@property (nonatomic, getter=isUserInteractionEnabled) BOOL userInteractionEnabled;
@property (nonatomic, readonly) SKNode *parent;
@property (nonatomic, readonly) NSArray *children;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, readonly) SKScene *scene;
@property (nonatomic, retain) SKPhysicsBody *physicsBody;
@property (nonatomic, retain) NSMutableDictionary *userData;

- (void)setScale:(CGFloat)scale;
- (void)addChild:(SKNode *)node;
- (void)insertChild:(SKNode *)node atIndex:(NSInteger)index;
- (void)removeChildrenInArray:(NSArray *)nodes;
- (void)removeAllChildren;
- (void)removeFromParent;
- (void)moveToParent:(SKNode *)parent;
- (SKNode *)childNodeWithName:(NSString *)name;
- (void)enumerateChildNodesWithName:(NSString *)name
		usingBlock:(void (^)(SKNode *node, BOOL *stop))block;
- (NSArray *)objectForKeyedSubscript:(NSString *)name;
- (BOOL)inParentHierarchy:(SKNode *)parent;

- (void)runAction:(SKAction *)action;
- (void)runAction:(SKAction *)action completion:(void (^)(void))block;
- (void)runAction:(SKAction *)action withKey:(NSString *)key;
- (BOOL)hasActions;
- (SKAction *)actionForKey:(NSString *)key;
- (void)removeActionForKey:(NSString *)key;
- (void)removeAllActions;

- (BOOL)containsPoint:(CGPoint)p;
- (SKNode *)nodeAtPoint:(CGPoint)p;
- (NSArray *)nodesAtPoint:(CGPoint)p;
- (CGPoint)convertPoint:(CGPoint)point fromNode:(SKNode *)node;
- (CGPoint)convertPoint:(CGPoint)point toNode:(SKNode *)node;
- (BOOL)intersectsNode:(SKNode *)node;
- (BOOL)isEqualToNode:(SKNode *)node;

@end

/* The mouse location of an event in the coordinates of a node. */
@interface NSEvent (SKNodeEvent)
- (CGPoint)locationInNode:(SKNode *)node;
@end
