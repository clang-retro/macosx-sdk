/*
 * SCNMaterial.h: the material of a geometry.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>

@class SCNMaterialProperty, SCNProgram;
@protocol SCNProgramDelegate;

/* The lighting models. */
SCN_EXTERN NSString *const SCNLightingModelPhong;
SCN_EXTERN NSString *const SCNLightingModelBlinn;
SCN_EXTERN NSString *const SCNLightingModelLambert;
SCN_EXTERN NSString *const SCNLightingModelConstant;

/* The faces to cull. */
typedef enum {
	SCNCullBack = 0,
	SCNCullFront = 1
} SCNCullMode;

/* How the material is transparent. */
typedef enum {
	SCNTransparencyModeAOne = 0,
	SCNTransparencyModeRGBZero = 1
} SCNTransparencyMode;

/* The appearance of the surface of a geometry. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNMaterial : NSObject <SCNAnimatable, NSCopying>

+ (SCNMaterial *)material;

@property(nonatomic, copy) NSString *name;
@property(nonatomic, readonly) SCNMaterialProperty *diffuse;
@property(nonatomic, readonly) SCNMaterialProperty *ambient;
@property(nonatomic, readonly) SCNMaterialProperty *specular;
@property(nonatomic, readonly) SCNMaterialProperty *emission;
@property(nonatomic, readonly) SCNMaterialProperty *transparent;
@property(nonatomic, readonly) SCNMaterialProperty *reflective;
@property(nonatomic, readonly) SCNMaterialProperty *multiply;
@property(nonatomic, readonly) SCNMaterialProperty *normal;
@property(nonatomic) CGFloat shininess;
@property(nonatomic) CGFloat transparency;
@property(nonatomic, copy) NSString *lightingModelName;
@property(nonatomic) BOOL litPerPixel;
@property(nonatomic, getter=isDoubleSided) BOOL doubleSided;
@property(nonatomic) SCNCullMode cullMode;
@property(nonatomic) SCNTransparencyMode transparencyMode;
@property(nonatomic) BOOL locksAmbientWithDiffuse;
@property(nonatomic) BOOL writesToDepthBuffer;
@property(nonatomic, retain) SCNProgram *program;

- (void)handleBindingOfSymbol:(NSString *)symbol usingBlock:(void (^)(unsigned int programID, unsigned int location, id renderedNode, id renderer))block;
- (void)handleUnbindingOfSymbol:(NSString *)symbol usingBlock:(void (^)(unsigned int programID, unsigned int location, id renderedNode, id renderer))block;

@end
