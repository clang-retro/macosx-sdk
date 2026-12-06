/*
 * SCNScene.h: a scene: a graph of nodes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

@class SCNNode, SCNSceneSource;

/* The keys of the attributes of a scene. */
SCN_EXTERN NSString *const SCNSceneStartTimeAttributeKey;
SCN_EXTERN NSString *const SCNSceneEndTimeAttributeKey;
SCN_EXTERN NSString *const SCNSceneFrameRateAttributeKey;

/* A scene. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNScene : NSObject

+ (id)scene;
+ (id)sceneWithURL:(NSURL *)url options:(NSDictionary *)options error:(NSError **)error;

@property(nonatomic, readonly) SCNNode *rootNode;

- (id)attributeForKey:(NSString *)key;
- (void)setAttribute:(id)attribute forKey:(NSString *)key;

@end
