/*
 * SCNHitTest.h: the results of a hit test.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

@class SCNNode;

/* The keys of the options of a hit test. */
SCN_EXTERN NSString *const SCNHitTestFirstFoundOnlyKey;
SCN_EXTERN NSString *const SCNHitTestSortResultsKey;
SCN_EXTERN NSString *const SCNHitTestClipToZRangeKey;
SCN_EXTERN NSString *const SCNHitTestBackFaceCullingKey;
SCN_EXTERN NSString *const SCNHitTestBoundingBoxOnlyKey;
SCN_EXTERN NSString *const SCNHitTestIgnoreChildNodesKey;
SCN_EXTERN NSString *const SCNHitTestRootNodeKey;

/* A hit of a geometry. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNHitTestResult : NSObject

@property(nonatomic, readonly) SCNNode *node;
@property(nonatomic, readonly) NSInteger geometryIndex;
@property(nonatomic, readonly) NSInteger faceIndex;
@property(nonatomic, readonly) SCNVector3 localCoordinates;
@property(nonatomic, readonly) SCNVector3 worldCoordinates;
@property(nonatomic, readonly) SCNVector3 localNormal;
@property(nonatomic, readonly) SCNVector3 worldNormal;
@property(nonatomic, readonly) SCNMatrix4 modelTransform;

- (CGPoint)textureCoordinatesWithMappingChannel:(NSInteger)channel;

@end
