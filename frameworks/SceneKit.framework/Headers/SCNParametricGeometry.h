/*
 * SCNParametricGeometry.h: the built-in geometries: planes, boxes, spheres, text and others.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <AppKit/AppKit.h>
#import <SceneKit/SCNGeometry.h>

/* A rectangle. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNPlane : SCNGeometry
+ (SCNPlane *)planeWithWidth:(CGFloat)width height:(CGFloat)height;
@property(nonatomic) CGFloat width;
@property(nonatomic) CGFloat height;
@property(nonatomic) NSInteger widthSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@end

/* A box with rounded edges. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNBox : SCNGeometry
+ (SCNBox *)boxWithWidth:(CGFloat)width height:(CGFloat)height length:(CGFloat)length chamferRadius:(CGFloat)chamferRadius;
@property(nonatomic) CGFloat width;
@property(nonatomic) CGFloat height;
@property(nonatomic) CGFloat length;
@property(nonatomic) CGFloat chamferRadius;
@property(nonatomic) NSInteger widthSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@property(nonatomic) NSInteger lengthSegmentCount;
@property(nonatomic) NSInteger chamferSegmentCount;
@end

/* A pyramid. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNPyramid : SCNGeometry
+ (SCNPyramid *)pyramidWithWidth:(CGFloat)width height:(CGFloat)height length:(CGFloat)length;
@property(nonatomic) CGFloat width;
@property(nonatomic) CGFloat height;
@property(nonatomic) CGFloat length;
@property(nonatomic) NSInteger widthSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@property(nonatomic) NSInteger lengthSegmentCount;
@end

/* A sphere. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNSphere : SCNGeometry
+ (SCNSphere *)sphereWithRadius:(CGFloat)radius;
@property(nonatomic) CGFloat radius;
@property(nonatomic) NSInteger segmentCount;
@end

/* A cylinder. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNCylinder : SCNGeometry
+ (SCNCylinder *)cylinderWithRadius:(CGFloat)radius height:(CGFloat)height;
@property(nonatomic) CGFloat radius;
@property(nonatomic) CGFloat height;
@property(nonatomic) NSInteger radialSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@end

/* A cone. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNCone : SCNGeometry
+ (SCNCone *)coneWithTopRadius:(CGFloat)topRadius bottomRadius:(CGFloat)bottomRadius height:(CGFloat)height;
@property(nonatomic) CGFloat topRadius;
@property(nonatomic) CGFloat bottomRadius;
@property(nonatomic) CGFloat height;
@property(nonatomic) NSInteger radialSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@end

/* A tube. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNTube : SCNGeometry
+ (SCNTube *)tubeWithInnerRadius:(CGFloat)innerRadius outerRadius:(CGFloat)outerRadius height:(CGFloat)height;
@property(nonatomic) CGFloat innerRadius;
@property(nonatomic) CGFloat outerRadius;
@property(nonatomic) CGFloat height;
@property(nonatomic) NSInteger radialSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@end

/* A capsule. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNCapsule : SCNGeometry
+ (SCNCapsule *)capsuleWithCapRadius:(CGFloat)capRadius height:(CGFloat)height;
@property(nonatomic) CGFloat capRadius;
@property(nonatomic) CGFloat height;
@property(nonatomic) NSInteger radialSegmentCount;
@property(nonatomic) NSInteger heightSegmentCount;
@property(nonatomic) NSInteger capSegmentCount;
@end

/* A torus. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNTorus : SCNGeometry
+ (SCNTorus *)torusWithRingRadius:(CGFloat)ringRadius pipeRadius:(CGFloat)pipeRadius;
@property(nonatomic) CGFloat ringRadius;
@property(nonatomic) CGFloat pipeRadius;
@property(nonatomic) NSInteger ringSegmentCount;
@property(nonatomic) NSInteger pipeSegmentCount;
@end

/* An infinite plane that can reflect the scene. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNFloor : SCNGeometry
+ (SCNFloor *)floor;
@property(nonatomic) CGFloat reflectivity;
@property(nonatomic) CGFloat reflectionFalloffStart;
@property(nonatomic) CGFloat reflectionFalloffEnd;
@end

/* Text with an extrusion depth. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNText : SCNGeometry
+ (SCNText *)textWithString:(id)string extrusionDepth:(CGFloat)extrusionDepth;
@property(nonatomic) CGFloat extrusionDepth;
@property(nonatomic, copy) id string;
@property(nonatomic, retain) NSFont *font;
@property(nonatomic, getter=isWrapped) BOOL wrapped;
@property(nonatomic) CGRect containerFrame;
@property(nonatomic, copy) NSString *alignmentMode;
@property(nonatomic, copy) NSString *truncationMode;
@property(nonatomic, retain) NSBezierPath *chamferProfile;
@property(nonatomic) CGFloat chamferRadius;
@end
