/*
 * SCNNode.h: a node of the scene graph.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>
#import <SceneKit/SCNBoundingVolume.h>

@class SCNLight, SCNCamera, SCNGeometry;
@protocol SCNNodeRendererDelegate;

/* A node: a transform, and optionally a geometry, a light and a camera. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNNode : NSObject <NSCopying, SCNAnimatable, SCNBoundingVolume>

+ (SCNNode *)node;
+ (SCNNode *)nodeWithGeometry:(SCNGeometry *)geometry;

@property(nonatomic, copy) NSString *name;
@property(nonatomic, retain) SCNLight *light;
@property(nonatomic, retain) SCNCamera *camera;
@property(nonatomic, retain) SCNGeometry *geometry;
@property(nonatomic) SCNMatrix4 transform;
@property(nonatomic) SCNVector3 position;
@property(nonatomic) SCNVector4 rotation;
@property(nonatomic) SCNVector3 scale;
@property(nonatomic) SCNMatrix4 pivot;
@property(nonatomic, readonly) SCNMatrix4 worldTransform;
@property(nonatomic, getter=isHidden) BOOL hidden;
@property(nonatomic) CGFloat opacity;
@property(nonatomic) NSInteger renderingOrder;
@property(nonatomic, readonly) SCNNode *parentNode;
@property(nonatomic, readonly) NSArray *childNodes;
@property(nonatomic, assign) id <SCNNodeRendererDelegate> rendererDelegate;

- (SCNNode *)clone;
- (void)addChildNode:(SCNNode *)child;
- (void)insertChildNode:(SCNNode *)child atIndex:(NSUInteger)index;
- (void)removeFromParentNode;
- (void)replaceChildNode:(SCNNode *)oldChild with:(SCNNode *)newChild;
- (SCNNode *)childNodeWithName:(NSString *)name recursively:(BOOL)recursively;
- (NSArray *)childNodesPassingTest:(BOOL (^)(SCNNode *child, BOOL *stop))predicate;
- (SCNVector3)convertPosition:(SCNVector3)position toNode:(SCNNode *)node;
- (SCNVector3)convertPosition:(SCNVector3)position fromNode:(SCNNode *)node;
- (SCNMatrix4)convertTransform:(SCNMatrix4)transform toNode:(SCNNode *)node;
- (SCNMatrix4)convertTransform:(SCNMatrix4)transform fromNode:(SCNNode *)node;

@end

/* The delegate that draws the content of a node with OpenGL. */
@protocol SCNNodeRendererDelegate <NSObject>
@optional
- (void)renderNode:(SCNNode *)node renderer:(id)renderer arguments:(NSDictionary *)arguments;
@end

/* The keys of the arguments of renderNode:renderer:arguments:. */
SCN_EXTERN NSString *const SCNModelTransform;
SCN_EXTERN NSString *const SCNViewTransform;
SCN_EXTERN NSString *const SCNProjectionTransform;
SCN_EXTERN NSString *const SCNNormalTransform;
SCN_EXTERN NSString *const SCNModelViewTransform;
SCN_EXTERN NSString *const SCNModelViewProjectionTransform;
