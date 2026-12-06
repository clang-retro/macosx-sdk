/*
 * SCNMaterialProperty.h: a property of a material: a color or an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>

/* The filters of a texture. */
typedef enum {
	SCNNoFiltering = 0,
	SCNNearestFiltering = 1,
	SCNLinearFiltering = 2
} SCNFilterMode;

/* How a texture repeats. */
typedef enum {
	SCNRepeat = 1,
	SCNClamp = 2,
	SCNClampToBorder = 3,
	SCNMirror = 4
} SCNWrapMode;

/* The color or the image of one property of a material. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNMaterialProperty : NSObject <SCNAnimatable>

@property(nonatomic, retain) id contents;
@property(nonatomic) SCNFilterMode minificationFilter;
@property(nonatomic) SCNFilterMode magnificationFilter;
@property(nonatomic) SCNFilterMode mipFilter;
@property(nonatomic) CATransform3D contentsTransform;
@property(nonatomic) SCNWrapMode wrapS;
@property(nonatomic) SCNWrapMode wrapT;
@property(nonatomic, retain) id borderColor;
@property(nonatomic) CGFloat intensity;

@end
